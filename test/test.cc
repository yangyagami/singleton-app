#include <unistd.h>

#include <cstdlib>

#include <QDebug>
#include <QObject>
#include <QJsonObject>
#include <QJsonDocument>
#include <QQmlApplicationEngine>

#include "singleton_app/singleton_app.h"

int main(int argc, char *argv[]) {
  SingletonApp app("app", "0.1.0", "legendkaitian", "legendkaitian.com",
                   argc, argv);

  if (app.isRunning()) {
    qDebug() << "Application is already running!";
    QJsonObject msg;
    msg.insert("event", "activate");
    QJsonDocument doc{ msg };
    app.sendMessage(doc.toJson());
    return 0;
  }

  qDebug() << "Begin running app.";
  QQmlApplicationEngine *engine = new QQmlApplicationEngine(&app);
  engine->load("qrc:/Main.qml");

  QObject::connect(&app, &SingletonApp::newMessageReceived,
                   [](const QString &msg){
                     qDebug() << "New message received:" << msg;
                     qApp->quit();
                   });

  return app.exec();
}
