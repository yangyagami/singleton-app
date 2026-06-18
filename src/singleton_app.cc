#include <QApplication>
#include <QString>
#include <QLocalSocket>
#include <QLocalServer>
#include <QObject>
#include <QJsonDocument>

#include "singleton_app/singleton_app.h"

class SingletonAppPrivate : public QObject {
  Q_OBJECT
  Q_DECLARE_PUBLIC(SingletonApp)
 public:
  SingletonAppPrivate(SingletonApp *q,
                      const QString &appName,
                      const QString &appVersion,
                      const QString &organizationName,
                      const QString &organizationDomain,
                      int &argc, char **argv)
      : QObject{ nullptr },
        q_ptr{ q } {
    Q_ASSERT(appName != "" && organizationName != "");

    const QString SERVER_NAME = organizationName + "." + appName;
    client.setServerName(SERVER_NAME);

    client.connectToServer();

    if (client.waitForConnected()) {
      return;
    }

    QObject::connect(&server, &QLocalServer::newConnection, this,
                     &SingletonAppPrivate::handleNewConnection);
    QLocalServer::removeServer(SERVER_NAME);
    if (!server.listen(SERVER_NAME)) {
      if (QLocalServer::removeServer(SERVER_NAME)) {
        server.listen(SERVER_NAME);
      } else {
        qFatal("Cannot listen local server: %s", qPrintable(SERVER_NAME));
      }
    }
  }

 public slots:
  void handleNewConnection() {
    auto new_client = server.nextPendingConnection();
    QObject::connect(new_client, &QLocalSocket::disconnected,
                     new_client, &QObject::deleteLater);
    QObject::connect(new_client, &QLocalSocket::readyRead, this,
                     &SingletonAppPrivate::handleReadyRead);
  }

  void handleReadyRead() {
    auto c = qobject_cast<QLocalSocket*>(sender());
    Q_Q(SingletonApp);
    emit q->newMessageReceived(c->readAll());
  }

 public:
  SingletonApp *q_ptr;
  QLocalServer server;
  QLocalSocket client;
};

SingletonApp::SingletonApp(const QString &appName,
                           const QString &appVersion,
                           const QString &organizationName,
                           const QString &organizationDomain,
                           int &argc, char **argv)
    : QApplication{ argc, argv } {
  setApplicationName(appName);
  setApplicationVersion(appVersion);
  setOrganizationName(organizationName);
  setOrganizationDomain(organizationDomain);
  d_ptr = new SingletonAppPrivate(this, appName, appVersion,
                                  organizationName, organizationDomain,
                                  argc, argv);
}

SingletonApp::~SingletonApp() {
  delete d_ptr;
}

bool SingletonApp::isRunning() {
  Q_D(SingletonApp);
  return d->client.waitForConnected();
}

void SingletonApp::sendMessage(const QString &msg) {
  Q_D(SingletonApp);
  d->client.write(msg.toUtf8());
  // d->client.flush();
  d->client.waitForBytesWritten();
}

#include "singleton_app.moc"
