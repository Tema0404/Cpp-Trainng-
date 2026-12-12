#ifndef DATABASECONTROLLER_H
#define DATABASECONTROLLER_H

#include "StructuresData.h"
#include <QtSql/QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

class DataBaseController
{
public:
    DataBaseController();
    TestsList getTestsList(int userId);
    DbErrorCode changeCompleteTest(int userId, int interviewId, int complete);
    QJsonObject getRandomQuestion();
private:
    QSqlDatabase connect_;
    QJsonArray parseJsonArray(const QString &jsonString);
};

#endif // DATABASECONTROLLER_H
