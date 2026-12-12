#include "DataBaseController.h"

TheoryComplete DataBaseController::getCompleteTheory(int userId)
{
    //Получение id прочтенных теорий
    QSqlQuery queryIsComplete;

    queryIsComplete.prepare(R"(SELECT theoryid
FROM complete
WHERE uid = :userId)");
    queryIsComplete.bindValue(":userId", userId);
    queryIsComplete.exec();

    TheoryComplete answer;
    answer.error = DbErrorCode::NoError;
    answer.uid = userId;

    if(!queryIsComplete.isActive()){
        answer.error = DbErrorCode::QueryExecutionFailed;
    }
    else {
        QSet<int> numComplete;
        while(queryIsComplete.next()){
            numComplete.insert(queryIsComplete.value("theoryid").toInt());
        }
        answer.completeTheory = numComplete;
        return answer;
    }

    return answer;
}

DataBaseController::DataBaseController() {
    //Устанавливает соединение с БД
    connect_ = QSqlDatabase::addDatabase("QSQLITE");
    const QString path = qEnvironmentVariable("DB_PATH", "dbTheory.db");
    connect_.setDatabaseName(path);

    if(!connect_.open()){
        qDebug() << "Ошибка открытия БД с теорией" << connect_.lastError().text();
    }
    else{
        qDebug() << "БД с теорией успешно открыта";
    }

    QSqlQuery query(connect_);
    if(!query.exec("CREATE TABLE IF NOT EXISTS complete("
                "uid integer not null, theoryid integer not null)")){
        qDebug() << "Не удалось создать таблицу complete:" << query.lastError().text();
    }
}

TheoryList DataBaseController::getTheoryList(int userId)
{
    //Получение полного списка теоретических материалов с указанием,

    TheoryList answer;

    //Проверка наличия теории в БД
    QSqlQuery queryCountTheory(R"(SELECT COUNT(*)
FROM theory)");
    int countTheory = 0;
    if(queryCountTheory.next()){
        countTheory = queryCountTheory.value(0).toInt();
        answer.list.reserve(countTheory);
        qDebug() << "Количество теории: " << countTheory;
    }
    else{
        qDebug() << "Ошбика запроса количества теории";
        answer.error = DbErrorCode::QueryExecutionFailed;
        return answer;
    }

    //Получение всей теории из БД
    QSqlQuery query;
    query.prepare(R"(SELECT rowid, *
FROM theory)");
    query.exec();

    if(!query.isActive()){
        qDebug() << "Не удалось получить данные теории";
        answer.error = DbErrorCode::QueryExecutionFailed;
    }
    else{
        QSqlRecord rec = query.record();
        int theoryId = rec.indexOf("rowid");
        int titleIndex = rec.indexOf("title");
        int contentIndex = rec.indexOf("content");
        int urlIndex = rec.indexOf("url");

        TheoryComplete complete = getCompleteTheory(userId);

        while(query.next()){
            answer.list.push_back(
                {
                    query.value(theoryId).toInt(),
                    query.value(titleIndex).toString(),
                    query.value(contentIndex).toString(),
                    query.value(urlIndex).toString(),
                    complete.completeTheory.contains(query.value(theoryId).toInt()) ?
                            true : false
                });
            qDebug() << query.value(titleIndex).toString() << ' ';
        }
        answer.error = DbErrorCode::NoError;


    }
    return answer;
}

DbErrorCode DataBaseController::changeCompleteTheory(int userId, int theoryId, bool newComplete)
{
    //Изменение статуса прочтения теории
    DbErrorCode result;

    //Формирование запроса на обновление данных
    QSqlQuery queryNewComplete;
    if(newComplete){
        queryNewComplete.prepare(R"(INSERT INTO complete
VALUES (:uid, :theoryId))");
        queryNewComplete.bindValue(":uid", userId);
        queryNewComplete.bindValue(":theoryId", theoryId);
    }
    else{        
        queryNewComplete.prepare(R"(DELETE FROM complete
WHERE uid = :uid AND theoryid = :theoryid)");
        queryNewComplete.bindValue(":uid", userId);
        queryNewComplete.bindValue(":theoryid", theoryId);
    }

    //Проверка запроса
    queryNewComplete.exec();
    if(!queryNewComplete.isActive()){
        qDebug() << "Не удалось обновить данные";
        result = DbErrorCode::QueryExecutionFailed;
    }
    else{
        qDebug() << "Данные успешно обновлены";
        result = DbErrorCode::NoError;
    }

    return result;
}
