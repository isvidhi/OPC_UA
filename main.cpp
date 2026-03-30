#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "opcuamanager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    OpcUaManager manager;

    QQmlApplicationEngine engine;

    // expose only OpcUaManager to QML
    engine.rootContext()->setContextProperty("manager", &manager);

    engine.loadFromModule("OPCUA", "Main");

    return app.exec();
}
