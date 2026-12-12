#ifndef DATABASECONTROLLER_H
#define DATABASECONTROLLER_H

#include "StructuresData.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlError>
#include <QSet>
#include <QJsonArray>


class DataBaseController
{
private:
    TheoryComplete getCompleteTheory(int userId);
public:
    DataBaseController();
    TheoryList getTheoryList(int userId);
    DbErrorCode changeCompleteTheory(int userId, int theoryId, bool newComplete);

private:
    QSqlDatabase connect_;
};

#endif // DATABASECONTROLLER_H
