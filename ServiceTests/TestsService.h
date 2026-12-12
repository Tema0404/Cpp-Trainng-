#ifndef TESTSSERVICE_H
#define TESTSSERVICE_H

#include <QObject>
#include "DataBasecontroller.h"
#include <QJsonObject>
#include <QJsonDocument>

class TestsService : public QObject
{
    Q_OBJECT
public:
    explicit TestsService(QObject *parent = nullptr);

    QJsonDocument processGetInterviewList(int userId, int &httpCode, QString &errorMsg);
    QJsonDocument processChangeComplete(int userId, int interviewId, int complete, int &httpCode, QString &errorMsg);
    QJsonDocument processSubmitAnswers(int userId, int interviewId, const QJsonArray &answers, int &httpCode, QString &errorMsg);
    QJsonDocument processGetRandomQuestion(int &httpCode, QString &errorMsg);
private:
    DataBaseController db_;
};

#endif // TESTSSERVICE_H
