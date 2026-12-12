#ifndef SERVER_H
#define SERVER_H

#include "AuthorizationService.h"
#include <QObject>
#include <QtHttpServer/qhttpserver.h>
#include <QHttpServerResponse>
#include <QTcpServer>

class Server : public QObject
{
    Q_OBJECT
public:
    explicit Server(QObject *parent = nullptr);
    void startServer(quint16 port);
private:
    QHttpServer server_;
    AuthorizationService authSercive_;
};

#endif // SERVER_H
