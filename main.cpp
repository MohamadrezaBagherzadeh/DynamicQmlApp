#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDir>

#include "BackendManager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName("RONIA");
    QCoreApplication::setApplicationName("DynamicQmlApp");

    QQmlApplicationEngine engine;

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    BackendManager backend;
    engine.rootContext()->setContextProperty("backend", &backend);

    backend.loadBackendConfig(QDir::currentPath() + "/configs/backend_5.json");
    backend.loadFrontendConfig(QDir::currentPath() + "/configs/frontend_5.json");

    engine.loadFromModule("DynamicQmlApp", "Main");

    return app.exec();
}
