#include "acpclient.h"
#include <QDebug>

AcpClient::AcpClient(QObject *parent)
    : QObject(parent)
    , m_process(nullptr)
    , m_connected(false)
    , m_nextId(1)
{
}

AcpClient::~AcpClient()
{
    disconnectFromAgent();
}

bool AcpClient::isConnected() const
{
    return m_connected;
}

QString AcpClient::lastError() const
{
    return m_lastError;
}

void AcpClient::connectToAgent(const QString &agentCommand)
{
    if (m_process) {
        disconnectFromAgent();
    }

    m_process = new QProcess(this);
    m_process->setProcessChannelMode(QProcess::SeparateChannels);

    connect(m_process, &QProcess::readyReadStandardOutput, this, &AcpClient::onProcessReadyRead);
    connect(m_process, static_cast<void(QProcess::*)(QProcess::ProcessError)>(&QProcess::errorOccurred),
            this, &AcpClient::onProcessErrorOccurred);
    connect(m_process, &QProcess::stateChanged, this, &AcpClient::onProcessStateChanged);

    QString program;
    QStringList args;
    if (agentCommand.contains(' ')) {
        QStringList parts = agentCommand.split(' ', QString::SkipEmptyParts);
        program = parts.takeFirst();
        args = parts;
    } else {
        program = agentCommand;
    }

    m_process->start(program, args);

    if (!m_process->waitForStarted(5000)) {
        setLastError(tr("Kunne ikke starte agentprocessen: %1").arg(program));
        return;
    }

    QJsonObject initializeParams;
    initializeParams["protocolVersion"] = "1.0";
    initializeParams["clientInfo"] = QJsonObject{
        {"name", "Skrynja 3B"},
        {"version", "1.0.0"}
    };
    initializeParams["capabilities"] = QJsonObject{
        {"prompts", true},
        {"streaming", true},
        {"toolCalls", true},
        {"fileAccess", true}
    };

    sendRequest("initialize", initializeParams);
}

void AcpClient::disconnectFromAgent()
{
    if (m_process) {
        if (m_connected) {
            sendRequest("shutdown");
        }
        m_process->closeWriteChannel();
        m_process->waitForFinished(3000);
        if (m_process->state() == QProcess::Running) {
            m_process->terminate();
            m_process->waitForFinished(2000);
            if (m_process->state() == QProcess::Running) {
                m_process->kill();
            }
        }
        m_process->deleteLater();
        m_process = nullptr;
    }
    setConnected(false);
}

void AcpClient::sendPrompt(const QString &prompt, const QVariantMap &context)
{
    if (!m_connected) {
        setLastError(tr("Ikke forbundet til agenten"));
        return;
    }

    QJsonObject params;
    params["prompt"] = prompt;
    if (!context.isEmpty()) {
        params["context"] = QJsonObject::fromVariantMap(context);
    }
    params["stream"] = true;

    sendRequest("prompt", params);
}

void AcpClient::sendRequest(const QString &method, const QVariantMap &params)
{
    QJsonObject message;
    message["jsonrpc"] = "2.0";
    message["id"] = m_nextId++;
    message["method"] = method;
    if (!params.isEmpty()) {
        message["params"] = QJsonObject::fromVariantMap(params);
    }
    sendJsonRpc(message);
}

void AcpClient::cancelRequest(int requestId)
{
    QJsonObject params;
    params["id"] = requestId;
    sendRequest("cancel", params);
}

void AcpClient::sendJsonRpc(const QJsonObject &message)
{
    if (!m_process || m_process->state() != QProcess::Running) {
        setLastError(tr("Agentprocessen kører ikke"));
        return;
    }

    QJsonDocument doc(message);
    QByteArray data = doc.toJson(QJsonDocument::Compact);
    data.append('\n');

    m_process->write(data);
    m_process->flush();
}

void AcpClient::onProcessReadyRead()
{
    if (!m_process) return;

    m_readBuffer.append(m_process->readAllStandardOutput());

    int newlinePos;
    while ((newlinePos = m_readBuffer.indexOf('\n')) >= 0) {
        QByteArray line = m_readBuffer.left(newlinePos);
        m_readBuffer.remove(0, newlinePos + 1);

        line = line.trimmed();
        if (line.isEmpty()) continue;

        QJsonParseError parseError;
        QJsonDocument doc = QJsonDocument::fromJson(line, &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            qWarning() << "ACP parsefejl:" << parseError.errorString() << "i linje:" << line;
            continue;
        }

        handleMessage(doc.object());
    }
}

void AcpClient::handleMessage(const QJsonObject &message)
{
    if (message.contains("method")) {
        handleNotification(message);
    } else if (message.contains("result") || message.contains("error")) {
        handleResponse(message);
    }
}

void AcpClient::handleResponse(const QJsonObject &message)
{
    int id = message["id"].toInt();

    if (message.contains("error")) {
        QJsonObject error = message["error"].toObject();
        setLastError(QString("%1 (kode %2)").arg(error["message"].toString()).arg(error["code"].toInt()));
        emit responseReceived(id, QJsonObject());
        return;
    }

    QJsonObject result = message["result"].toObject();
    emit responseReceived(id, result);

    if (!m_connected && id == 1) {
        setConnected(true);
    }
}

void AcpClient::handleNotification(const QJsonObject &message)
{
    QString method = message["method"].toString();
    QJsonObject params = message["params"].toObject();

    emit notificationReceived(method, params);

    if (method == "prompt/stream") {
        QString chunk = params["chunk"].toString();
        emit streamChunkReceived(chunk);
    } else if (method == "prompt/complete") {
        QString text = params["text"].toString();
        emit promptResponseReceived(text);
    } else if (method == "agent/status") {
        QString status = params["status"].toString();
        emit agentThinking(status);
    } else if (method == "tool/call") {
        QString toolName = params["name"].toString();
        QJsonObject args = params["arguments"].toObject();
        emit toolCallReceived(toolName, args);
    }
}

void AcpClient::onProcessErrorOccurred(QProcess::ProcessError error)
{
    Q_UNUSED(error)
    if (m_process) {
        setLastError(tr("Agentprocesfejl: %1").arg(m_process->errorString()));
    }
}

void AcpClient::onProcessStateChanged(QProcess::ProcessState state)
{
    if (state == QProcess::NotRunning && m_connected) {
        setConnected(false);
        setLastError(tr("Forbindelsen til agenten blev afbrudt"));
    }
}

void AcpClient::setConnected(bool connected)
{
    if (m_connected != connected) {
        m_connected = connected;
        emit connectedChanged();
    }
}

void AcpClient::setLastError(const QString &error)
{
    if (m_lastError != error) {
        m_lastError = error;
        emit lastErrorChanged();
    }
}
