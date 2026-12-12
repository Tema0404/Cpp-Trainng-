#include "Server.h"

Server::Server(QObject *parent)
    : QObject{parent}
{ }

//Запуск сервера
void Server::startServer(quint16 port)
{
    server_.route("/", [](){
        return QHttpServerResponse("Сервер запущен", QHttpServerResponder::StatusCode::Ok);
    });

    //Вход пользователя
    server_.route("/authorization", QHttpServerRequest::Method::Post,
                  [this](const QHttpServerRequest &request){

         //Проверка заголовка
        auto contentType = request.headers().value("Content-Type");
        if(contentType != "application/json"){
            return QHttpServerResponse(QHttpServerResponder::StatusCode::BadRequest);
        }

        //Парсинг запроса
        QByteArray body = request.body();
        QJsonDocument doc = QJsonDocument::fromJson(body);

        if(doc.isNull()){
            return QHttpServerResponse(QHttpServerResponder::StatusCode::BadRequest);
        }

        QJsonObject obj_request = doc.object();
        QString login = obj_request["login"].toString();
        QString password = obj_request["password"].toString();

        //Запрос к БД и отправка ответа
        AuthResult result = authSercive_.authorizeUser(login, password);
        QJsonDocument doc_answer(result.data);
        return QHttpServerResponse(doc_answer.toJson(),
                                   static_cast<QHttpServerResponder::StatusCode>(result.httpStatusCode));
    });

    //Регистрация пользователя
    server_.route("/registration", QHttpServerRequest::Method::Post,
                  [this](const QHttpServerRequest &request){

        //Проверка заголовка
        auto contentType = request.headers().value("Content-Type");
        if(contentType != "application/json"){
            return QHttpServerResponse(QHttpServerResponder::StatusCode::BadRequest);
        }

        //Парсинг запроса
        QByteArray body = request.body();
        QJsonDocument doc = QJsonDocument::fromJson(body);

        if(doc.isNull()){
            return QHttpServerResponse(QHttpServerResponder::StatusCode::BadRequest);
        }

        QJsonObject obj_request = doc.object();
        QString login = obj_request["login"].toString();
        QString password = obj_request["password"].toString();

        //Запрос к БД и отправка ответа
        AuthResult result = authSercive_.registrationUser(login, password);
        QJsonDocument doc_answer(result.data);
        return QHttpServerResponse(doc_answer.toJson(),
                                   static_cast<QHttpServerResponder::StatusCode>(result.httpStatusCode));
    });

    //Запуск сервера
    QTcpServer* tcpServer = new QTcpServer(this);
    if(tcpServer->listen(QHostAddress::Any, port)){
        qDebug() << "Сервер успешно запущен на порту: " << port;
    }
    else{
        qDebug() << "Ошибка запуска сервера";
    }
    server_.bind(tcpServer);
}

