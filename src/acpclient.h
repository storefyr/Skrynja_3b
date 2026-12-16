#ifndef ACPCLIENT_H
#define ACPCLIENT_H

#include <QObject>
#include <QProcess>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QTimer>
#include <QVariantMap>
#include <QQueue>

class AcpClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ isConnected NOTIFY connectedChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)

public:
    explicit AcpClient(QObject *parent = nullptr);
    ~AcpClient();

    bool isConnected() const;
    QString lastError() const;

    Q_INVOKABLE void connectToAgent(const QString &agentCommand);
    Q_INVOKABLE void disconnectFromAgent();
    Q_INVOKABLE void sendPrompt(const QString &prompt, const QVariantMap &context = QVariantMap());
    Q_INVOKABLE void sendRequest(const QString &method, const QVariantMap &params = QVariantMap());
    Q_INVOKABLE void cancelRequest(int requestId);

signals:
    void connectedChanged();
    void lastErrorChanged();
    void responseReceived(int id, const QJsonObject &result);
    void notificationReceived(const QString &method, const QJsonObject &params);
    void promptResponseReceived(const QString &text);
    void streamChunkReceived(const QString &chunk);
    void agentThinking(const QString &status);
    void toolCallReceived(const QString &toolName, const QJsonObject &arguments);

private slots:
    void onProcessReadyRead();
    void onProcessErrorOccurred(QProcess::ProcessError error);
    void onProcessStateChanged(QProcess::ProcessState state);

private:
    void sendJsonRpc(const QJsonObject &message);
    void handleMessage(const QJsonObject &message);
    void handleResponse(const QJsonObject &message);
    void handleNotification(const QJsonObject &message);
    void setConnected(bool connected);
    void setLastError(const QString &error);

    QProcess *m_process;
    bool m_connected;
    QString m_lastError;
    int m_nextId;
    QByteArray m_readBuffer;
};

#endif // ACPCLIENT_H
