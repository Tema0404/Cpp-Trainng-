#ifndef DATABASECONTROLLER_H
#define DATABASECONTROLLER_H

#include "StructuresData.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QJsonObject>
#include <QSqlRecord>
#include <QDate>

class DataBaseController
{
public:
    DataBaseController();
    userData getUserData(QString login, QString password);
    userData registartionUser(QString login, QString password);
private:
    QSqlDatabase connect_;
};

#endif // DATABASECONTROLLER_H
