#include "Server.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QHttpServerResponse>

Server::Server(QObject *parent) : QObject(parent) { }

void Server::startServer(quint16 port)
{
    server_.route("/", [](){
        return QHttpServerResponse("Сервер с интервью запущен",
                                   QHttpServerResponder::StatusCode::Ok);
    });

    //Получение списка собеседований
    server_.route("/interviewList", QHttpServerRequest::Method::Post,
                  [this](const QHttpServerRequest &request){
                      if (request.headers().value("Content-Type") != "application/json") {
                          return QHttpServerResponse
                              (QHttpServerResponder::StatusCode::BadRequest);
                      }

                      QJsonDocument doc = QJsonDocument::fromJson(request.body());
                      if (doc.isNull() || !doc.isObject()) {
                          return QHttpServerResponse
                              (QHttpServerResponder::StatusCode::BadRequest);
                      }

                      int userId = doc.object()["uid"].toInt();

                      int httpCode;
                      QString errorMsg;
                      QJsonDocument responseDoc =
                          testsService_.processGetInterviewList(userId, httpCode, errorMsg);

                      if (httpCode == 200) {
                          return QHttpServerResponse(responseDoc.toJson(),
                                                     QHttpServerResponder::StatusCode::Ok);
                      } else {
                          QJsonObject err;
                          err["errorMessage"] = errorMsg;
                          return QHttpServerResponse
                              (QJsonDocument(err).toJson(),
                                static_cast<QHttpServerResponder::StatusCode>(httpCode));
                      }
                  });

    //Изменение статуса выполнения
    server_.route("/changeComplete", QHttpServerRequest::Method::Post,
                  [this](const QHttpServerRequest &request){
                      if (request.headers().value("Content-Type") != "application/json") {
                          return QHttpServerResponse
                              (QHttpServerResponder::StatusCode::BadRequest);
                      }

                      QJsonDocument doc = QJsonDocument::fromJson(request.body());
                      if (doc.isNull() || !doc.isObject()) {
                          return QHttpServerResponse
                              (QHttpServerResponder::StatusCode::BadRequest);
                      }

                      QJsonObject obj = doc.object();
                      int userId = obj["uid"].toInt();
                      int interviewId = obj["interviewId"].toInt();
                      int complete = obj["complete"].toInt();

                      int httpCode;
                      QString errorMsg;
                      QJsonDocument responseDoc =
                          testsService_.processChangeComplete(userId, interviewId,
                            complete, httpCode, errorMsg);

                      if (httpCode == 200) {
                          return QHttpServerResponse(responseDoc.toJson(),
                                                     QHttpServerResponder::StatusCode::Ok);
                      } else {
                          QJsonObject err;
                          err["errorMessage"] = errorMsg;
                          return QHttpServerResponse
                              (QJsonDocument(err).toJson(),
                                static_cast<QHttpServerResponder::StatusCode>(httpCode));
                      }
                  });

    //Рандомный вопрос
    server_.route("/randomQuestion", QHttpServerRequest::Method::Post,
                  [this](const QHttpServerRequest &request){
                      int httpCode;
                      QString errorMsg;
                      QJsonDocument responseDoc =
                          testsService_.processGetRandomQuestion(httpCode, errorMsg);

                      if (httpCode == 200) {
                          return QHttpServerResponse(responseDoc.toJson(),
                                                     QHttpServerResponder::StatusCode::Ok);
                      } else {
                          QJsonObject err;
                          err["errorMessage"] = errorMsg;
                          return QHttpServerResponse
                              (QJsonDocument(err).toJson(),
                                static_cast<QHttpServerResponder::StatusCode>(httpCode));
                      }
                  });

    //Запуск сервера
    QTcpServer* tcpServer = new QTcpServer(this);
    if (tcpServer->listen(QHostAddress::Any, port)) {
        qDebug() << "Сервер успешно запущен на порту:" << port;
        server_.bind(tcpServer);
    } else {
        qDebug() << "Ошибка запуска сервера: " << tcpServer->errorString();
    }
}
