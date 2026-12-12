#include "TestsService.h"

TestsService::TestsService(QObject *parent) : QObject(parent) {}

QJsonDocument TestsService::processGetInterviewList(int userId,
                                                    int &httpCode, QString &errorMsg)
{
    //Получение списка собеседований
    httpCode = 200;
    errorMsg.clear();

    if (userId < 0) {
        httpCode = 400;
        errorMsg = "Некорректный userId";
        return QJsonDocument();
    }

    TestsList data = db_.getTestsList(userId);
    if (data.error == DbErrorCode::QueryExecutionFailed) {
        httpCode = 500;
        errorMsg = "Ошибка базы данных";
        return QJsonDocument();
    }

    QJsonObject resultObj;
    for (const TestItem &item : data.list) {
        QJsonObject inner;
        inner["interviewId"] = item.interviewId;
        inner["content"] = item.content;
        inner["complete"] = item.complete;
        inner["url"] = item.url;
        resultObj[item.title] = inner;
    }

    return QJsonDocument(resultObj);
}

QJsonDocument TestsService::processChangeComplete(int userId, int interviewId, int complete,
                                                  int &httpCode, QString &errorMsg)
{
    //Изменение статуса выполнения
    httpCode = 200;
    errorMsg.clear();

    if (userId < 0 || interviewId < 0) {
        httpCode = 400;
        errorMsg = "Некорректные идентификаторы";
        return QJsonDocument();
    }

    DbErrorCode code = db_.changeCompleteTest(userId, interviewId, complete);
    if (code == DbErrorCode::QueryExecutionFailed) {
        httpCode = 500;
        errorMsg = "Ошибка базы данных";
        return QJsonDocument();
    }

    QJsonObject response;
    response["interviewId"] = interviewId;
    return QJsonDocument(response);
}


QJsonDocument TestsService::processGetRandomQuestion(int &httpCode,
                                                     QString &errorMsg)
{
    httpCode = 200;
    errorMsg.clear();

    QJsonObject question = db_.getRandomQuestion();
    if (question.isEmpty()) {
        httpCode = 404;
        errorMsg = "Вопросы не найдены";
        return QJsonDocument();
    }

    return QJsonDocument(question);
}
