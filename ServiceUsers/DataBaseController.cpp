#include "DataBaseController.h"

DataBaseController::DataBaseController() {
    //Создание соединения с БД
    connect_ = QSqlDatabase::addDatabase("QSQLITE");

    QString path = qEnvironmentVariable("DB_PATH", "dbUsers.db");
    connect_.setDatabaseName(path);

    if(!connect_.open()){
        qDebug() << "Ошибка открытия БД с пользователями: " << connect_.lastError().text();
    }
    else{
        qDebug() << "БД с пользователями успешно открыта";
    }

    QSqlQuery query(connect_);
    if(!query.exec(R"(CREATE TABLE IF NOT EXISTS users(
        login TEXT NOT NULL UNIQUE,
        password TEXT NOT NULL,
        dateRegistration TEXT))"))
        qDebug() << "Не удалось создать таблицу users: " << query.lastError().text();
}

userData DataBaseController::getUserData(QString login_, QString password_)
{
    //Получение данных пользователя

    QSqlQuery query;
    query.prepare(R"(SELECT rowid, dateRegistration
FROM users
WHERE login = :login and password = :password)");
    query.bindValue(":login", login_);
    query.bindValue(":password", password_);

    query.exec();
    userData answer;

    if(!query.isActive()){
        qDebug() << "Не удается получить данные пользователя";
        // answer.errorMessage = "Неизвестная ошибка";
        answer.error = DbErrorCode::QueryExecutionFailed;
    }
    else if(!query.first()){
        qDebug() << "Пользователь не найден";
        // answer.errorMessage = "Неверный логин или пароль";
        answer.error = DbErrorCode::UserNotFound;
    }
    else{
        qDebug() << "Пользователь найден";
        answer.error = DbErrorCode::NoError;
        QSqlRecord rec = query.record();
        answer.login = login_;
        answer.userId = rec.value("rowid").toInt();
        answer.dateRegistration = rec.value("dateRegistration").toString();
    }

    return answer;
}

userData DataBaseController::registartionUser(QString login_, QString password_)
{
    //Регистрация польозвателя
    userData answer;

    //Проверка на то, свободен ли логин
    QSqlQuery query_frre_login;
    query_frre_login.prepare(R"(SELECT COUNT (*)
FROM users
WHERE login = :login)");
    query_frre_login.bindValue(":login", login_);
    if(!query_frre_login.exec()){
        answer.error = DbErrorCode::QueryExecutionFailed;
    }
    if(query_frre_login.next()){
        int count = query_frre_login.value(0).toInt();
        if(count > 0){
            qDebug() << "Логин занят";
            answer.error = DbErrorCode::LoginIsBusy;
            return answer;
        }
    }

    //Добавление пользователя в БД
    QSqlQuery query;
    query.prepare(R"(INSERT INTO users
VALUES (:login, :password, :date))");

    query.bindValue(":login", login_);
    query.bindValue(":password", password_);
    query.bindValue(":date", QDate::currentDate().toString("dd.MM.yyyy"));

    query.exec();

    if(!query.isActive()){
        qDebug() << "Не удалось зарегистрировать пользователя";
        answer.error = DbErrorCode::QueryExecutionFailed;
    }
    else{
        answer = this->getUserData(login_, password_);
        qDebug() << "Пользователь успешно зарегистрирован";
    }

    return answer;
}

