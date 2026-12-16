#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickView>
#include <QTranslator>
#include <QDir>
#include <sailfishapp.h>

#include "acpclient.h"

int main(int argc, char *argv[])
{
    QGuiApplication *app = SailfishApp::application(argc, argv);
    app->setOrganizationName("storefyr");
    app->setApplicationName("harbour-skrynja3b");

    QTranslator *translator = new QTranslator(app);
    QString locale = QLocale::system().name();
    if (translator->load(":/translations/harbour-skrynja3b-" + locale)) {
        app->installTranslator(translator);
    }

    AcpClient *acpClient = new AcpClient(app);

    QQuickView *view = SailfishApp::createView();
    view->rootContext()->setContextProperty("acpClient", acpClient);
    view->setSource(SailfishApp::pathTo("qml/skrynja3b.qml"));

    view->show();
    return app->exec();
}
