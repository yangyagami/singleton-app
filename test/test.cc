#include <unistd.h>

#include <QDebug>
#include <QObject>
#include <QJsonObject>
#include <QJsonDocument>

#include "singleton_app/singleton_app.h"

int main(int argc, char *argv[]) {
  SingletonApp app("tianxi", "0.1.0", "legendkaitian", argc, argv);

  if (app.isRunning()) {
    qDebug() << "Application is already running!";
    QJsonObject msg;
    msg.insert("event", "activate");
    QJsonDocument doc{ msg };
    app.sendMessage(doc.toJson());
    return 0;
  }

  qDebug() << "Begin running app.";

  QObject::connect(&app, &SingletonApp::newMessageReceived,
                   [](const QString &msg){
                     qDebug() << "New message received:" << msg;
                   });

  return app.run();
}
