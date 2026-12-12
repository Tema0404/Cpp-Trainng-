#include <QCoreApplication>
#include <QTimer>
#include "Server.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    Server server;
    server.startServer(8071);

    return a.exec();
}
