#include <QCoreApplication>
#include "Server.h"
#include <QTimer>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    Server server;
    server.startServer(8072);

    return a.exec();
}
