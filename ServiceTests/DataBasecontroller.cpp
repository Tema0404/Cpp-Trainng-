    #include "DataBasecontroller.h"

DataBaseController::DataBaseController()
{
    //Подключение к базе данных
    connect_ = QSqlDatabase::addDatabase("QSQLITE");

    const QString path = qEnvironmentVariable("DB_PATH", "dbTests.db");
    connect_.setDatabaseName(path);

    if (!connect_.open()) {
        qDebug() << "Ошибка открытия БД:" << connect_.lastError().text();
    } else {
        qDebug() << "БД успешно открыта";
    }

    QSqlQuery q(connect_);
    if (!q.exec("CREATE TABLE IF NOT EXISTS complete("
                "uid integer not null, interviewId integer not null, "
                "result integer default 0)")) {
        qDebug() << "Не удалось создать таблицу complete:" << q.lastError().text();
    }
}

QJsonArray DataBaseController::parseJsonArray(const QString &jsonString)
{
    //Парсинг строки в массив json
    QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8());
    if (!doc.isNull() && doc.isArray()) {
        return doc.array();
    }
    return QJsonArray();
}

TestsList DataBaseController::getTestsList(int userId)
{
    //Получение списка собеседований
    TestsList result;
    result.error = DbErrorCode::NoError;

    QSqlQuery queryInterviews("SELECT rowid, title FROM interview");
    if (!queryInterviews.exec()) {
        qDebug() << "Ошибка запроса интервью:" << queryInterviews.lastError().text();
        result.error = DbErrorCode::QueryExecutionFailed;
        return result;
    }

    while (queryInterviews.next()) {
        int interviewId = queryInterviews.value("rowid").toInt();
        QString title = queryInterviews.value("title").toString();

        QSqlQuery queryQuestions;
        queryQuestions.prepare("SELECT rowid, text, type, answers_json, correct_answers_json FROM questions WHERE interviewId = :interviewId");
        queryQuestions.bindValue(":interviewId", interviewId);
        if (!queryQuestions.exec()) {
            qDebug() << "Ошибка запроса вопросов для интервью" << interviewId << ":" << queryQuestions.lastError().text();
            result.error = DbErrorCode::QueryExecutionFailed;
            return result;
        }

        //Формирование массива вопросов
        QJsonArray questionsArray;
        while (queryQuestions.next()) {
            QJsonObject questionObj;
            questionObj["questionId"] = queryQuestions.value("rowid").toInt();
            questionObj["text"] = queryQuestions.value("text").toString();
            questionObj["type"] = queryQuestions.value("type").toString();

            questionObj["answers"] =
                parseJsonArray(
                    queryQuestions.value("answers_json").toString()
                    );

            questionObj["correctAnswer"] =
                parseJsonArray(
                    queryQuestions.value("correct_answers_json").toString()
                    );

            QString type = questionObj["type"].toString();
            if (type == "single") {
                questionObj["userAnswer"] = -1;
            } else if (type == "multiple") {
                questionObj["userAnswer"] = QJsonArray();
            } else {
                questionObj["userAnswer"] = "";
            }

            questionsArray.append(questionObj);
        }

        QJsonObject contentObj;
        contentObj["description"] = title;
        contentObj["questions"] = questionsArray;
        QJsonDocument contentDoc(contentObj);
        QString contentJson = QString::fromUtf8(contentDoc.toJson(QJsonDocument::Compact));

        int progress = 0;
        QSqlQuery queryComplete;
        queryComplete.prepare("SELECT result FROM complete WHERE uid = :uid AND interviewId = :interviewId");
        queryComplete.bindValue(":uid", userId);
        queryComplete.bindValue(":interviewId", interviewId);
        if (queryComplete.exec() && queryComplete.next()) {
            progress = queryComplete.value(0).toInt();
        }

        TestItem item;
        item.interviewId = interviewId;
        item.title = title;
        item.content = contentJson;
        item.complete = progress;
        item.url = "";
        result.list.append(item);
    }

    return result;
}

DbErrorCode DataBaseController::changeCompleteTest(int userId, int interviewId, int complete)
{
    //Изменение статуса выполнения
    if (complete < 0) complete = 0;
    if (complete > 100) complete = 100;

    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM complete WHERE uid = :uid AND interviewId = :interviewId");
    checkQuery.bindValue(":uid", userId);
    checkQuery.bindValue(":interviewId", interviewId);
    if (!checkQuery.exec() || !checkQuery.next()) {
        qDebug() << "Ошибка проверки существования записи:" << checkQuery.lastError().text();
        return DbErrorCode::QueryExecutionFailed;
    }
    bool exists = (checkQuery.value(0).toInt() > 0);

    QSqlQuery query;
    if (exists) {
        query.prepare("UPDATE complete SET result = :result WHERE uid = :uid AND interviewId = :interviewId");
    } else {
        query.prepare("INSERT INTO complete (uid, interviewId, result) VALUES (:uid, :interviewId, :result)");
    }
    query.bindValue(":uid", userId);
    query.bindValue(":interviewId", interviewId);
    query.bindValue(":result", complete);

    if (!query.exec()) {
        qDebug() << "Ошибка обновления complete:" << query.lastError().text();
        return DbErrorCode::QueryExecutionFailed;
    }
    return DbErrorCode::NoError;
}

QJsonObject DataBaseController::getRandomQuestion()
{
    //Получение рандомного вопроса

    QJsonObject result;
    QSqlQuery query;
    // Выбор случайной записи из таблицы questions
    query.prepare("SELECT rowid, text, type, answers_json, correct_answers_json, interviewId "
                  "FROM questions ORDER BY RANDOM() LIMIT 1");
    if (!query.exec()) {
        qDebug() << "Ошибка запроса случайного вопроса:" << query.lastError().text();
        return result;
    }

    if (query.next()) {
        result["questionId"] = query.value("rowid").toInt();
        result["text"] = query.value("text").toString();
        result["type"] = query.value("type").toString();
        result["answers"] = parseJsonArray(query.value("answers_json").toString());
        result["correctAnswer"] = parseJsonArray(query.value("correct_answers_json").toString());
        result["interviewId"] = query.value("interviewId").toInt();
    }
    return result;
}
