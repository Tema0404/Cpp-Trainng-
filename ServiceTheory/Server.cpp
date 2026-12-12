#include "Server.h"

Server::Server(QObject *parent)
    : QObject{parent}
{}

//Запуск сервера - принимает номер порта
void Server::startServer(quint16 port)
{
    server_.route("/", [](){
        return QHttpServerResponse("Сервер с теорией запущен", QHttpServerResponder::StatusCode::Ok);
    });

    //Получение списка теории
    server_.route("/theorylist", QHttpServerRequest::Method::Post,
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
        int userId = obj_request["uid"].toInt();

        //Запрос к БД
        TheoryResult result = theoryService_.getTheoryList(userId);
        if(result.success){
            return QHttpServerResponse(result.data, QHttpServerResponder::StatusCode::Ok);
        }
        else{
            return QHttpServerResponse(result.errorMessage,
                        static_cast<QHttpServerResponder::StatusCode>(result.httpStatusCode));
        }
    });

    //Изменение статуса прочтения теории
    server_.route("/changeComplete", QHttpServerRequest::Method::Post,
                  [this](const QHttpServerRequest& request){
                      auto contentType = request.headers().value("Content-Type");
        if(contentType != "application/json"){
                      return QHttpServerResponse(QHttpServerResponder::StatusCode::BadRequest);
        }

        QByteArray body = request.body();
        QJsonDocument doc = QJsonDocument::fromJson(body);
        if(doc.isNull()){
            return QHttpServerResponse(QHttpServerResponder::StatusCode::BadRequest);
        }
        QJsonObject obj_request = doc.object();
        int userId = obj_request["uid"].toInt();
        int theoryId = obj_request["theoryId"].toInt();
        bool newComplete = obj_request["complete"].toBool();

        CompleteChangeResult result = theoryService_.changeCompleteTheory(userId, theoryId, newComplete);
        if(result.success){
            qDebug() << "Изменено выполнение теории №" << theoryId << newComplete
                     << "userId:" << userId;
            return QHttpServerResponse(result.newComplete, QHttpServerResponder::StatusCode::Ok);
        }
        else{
            return QHttpServerResponse(result.errorMessage, QHttpServerResponder::StatusCode::InternalServerError);
        }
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
