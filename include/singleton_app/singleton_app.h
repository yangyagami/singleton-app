#ifndef SINGLETON_APP_SRC_SINGLETON_APP_H_
#define SINGLETON_APP_SRC_SINGLETON_APP_H_

#include <memory>

#include <QObject>
#include <QApplication>
#include <QString>

class SingletonAppPrivate;
class SingletonApp : public QApplication {
  Q_OBJECT
  Q_DECLARE_PRIVATE(SingletonApp);
 public:
  SingletonApp(const QString &appName, const QString &appVersion,
               const QString &organizationName, const QString &organizationDomain,
               int &argc, char **argv);
  ~SingletonApp();
  bool isRunning();
  void sendMessage(const QString &msg);

 signals:
  void newMessageReceived(const QString &msg);

 private:
  SingletonAppPrivate *d_ptr;
};

#endif  // SINGLETON_APP_SRC_SINGLETON_APP_H_
