#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QtHttpServer/qhttpserver.h>
#include <QHttpServerResponse>
#include <QTcpServer>
#include <QJsonDocument>
#include <QJsonObject>
#include "TestsService.h"

class Server : public QObject
{
    Q_OBJECT
public:
    explicit Server(QObject *parent = nullptr);
    void startServer(quint16 port);
private:
    QHttpServer server_;
    TestsService testsService_;
};

#endif // SERVER_H
