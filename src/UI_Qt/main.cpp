#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "Slime.h"


int main(int argc, char *argv[]){

    qDebug() << "Starting application";

    QGuiApplication app(argc, argv);

    Slime slime;

    qDebug() << "Application created";

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty(
        "backend", &slime
    );

    qDebug() << "Engine created";

    engine.loadFromModule("ChessUI", "Main");

    qDebug() << "Root objects:" << engine.rootObjects().size();

    if (engine.rootObjects().isEmpty()) {
        qCritical() << "Failed to load Main.qml";
        return -1;
    }

    qDebug() << "Starting event loop";

    return app.exec();
}