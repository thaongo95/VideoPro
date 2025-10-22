#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "videohandler.h"
#include "imageprovider.h"
#include <QQmlContext>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    auto *provider = new VideoImageProvider();
    engine.addImageProvider("video", provider);

    qmlRegisterSingletonInstance("Video", 1, 0, "VideoHandler", new VideoHandler(provider));

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("videoPro", "Main");

    return app.exec();
}
