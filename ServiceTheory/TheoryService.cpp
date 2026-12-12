#include "TheoryService.h"

TheoryService::TheoryService(QObject *parent)
    : QObject{parent}
{}

TheoryResult TheoryService::getTheoryList(int userId)
{
    //Получениеп списка теории.
    //Принимает id пользователя,
    //Возвращает - структуру TheoryResult с json-ом теорий
    TheoryResult result;
    result.success = false;

    if(userId < 0){
        result.httpStatusCode = 404;
        result.errorMessage = "Такого пользователя не существует";
        return result;
    }

    //запрос списка из бд
    TheoryList data = bdController_.getTheoryList(userId);

    //проверка выполнения запроса
    if(data.error == DbErrorCode::QueryExecutionFailed){
        result.httpStatusCode = 500;
        result.errorMessage = "Не удалось получить список теории";
        return result;
    }
    if(data.error == DbErrorCode::TheoryNotFound){
        result.httpStatusCode = 500;
        result.errorMessage = "Теория не найдено";
        return result;
    }

    //формирование корректного ответа
    result.success = true;
    result.httpStatusCode = 200;

    for(const Theory& el: data.list){
        QJsonObject obj;
        obj["theoryId"] = el.theoryId;
        obj["content"] = el.content;
        obj["url"] = el.url;
        obj["complete"] = el.isComplete;

        result.data[el.title] = obj;
    }
    return result;
}

CompleteChangeResult TheoryService::changeCompleteTheory(int userId, int theoryId, bool newComplete)
{
    //Изменение статуса выполнения
    CompleteChangeResult result;
    result.success = false;

    if(userId < 0 || theoryId < 0){
        result.httpStatusCode = 404;
        result.errorMessage = "Передан неверный индекс пользователя или теории";
        return result;
    }

    DbErrorCode data = bdController_.changeCompleteTheory(userId, theoryId, newComplete);

    if(data == DbErrorCode::QueryExecutionFailed){
        result.httpStatusCode = 500;
        result.errorMessage = "Ошибка выполнения изменения выполнения теории";
    }
    else if(data != DbErrorCode::NoError){
        result.httpStatusCode = 400;
        result.errorMessage = "Отправлены неверные данные";
    }
    else{
        result.success = true;
        result.httpStatusCode = 200;
        QJsonObject obj;
        obj["theoryId"] = theoryId;
        obj["newComplete"] = newComplete;
    }

    return result;
}
