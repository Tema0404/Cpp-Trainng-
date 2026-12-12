#include "ApiGateway.h"

//Клиент для обработки всех запросов---------------------------------------------
void HttpClient::postJson(const QUrl &url,
                          const QJsonObject &requestData,
                          std::function<void (const QJsonDocument&)> success,
                          std::function<void (const QJsonDocument&)> error)
{
    //Выполенине post-запроса
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setTransferTimeout(5000);

    QJsonDocument doc(requestData);
    QByteArray requestDataArray = doc.toJson();
    QNetworkReply* reply = manager_.post(request, requestDataArray);

    connect(reply, &QNetworkReply::finished, this,
            [this, reply, success, error]()
            {
                reply->deleteLater();

                QByteArray body = reply->readAll();
                QJsonDocument doc = QJsonDocument::fromJson(body);

                int statusCode = reply->attribute
                                 (QNetworkRequest::HttpStatusCodeAttribute).toInt();
                qDebug() << "status =" << statusCode;

                //Обработка ошибок
                if(reply->error() != QNetworkReply::NoError
                    || statusCode < 200 || statusCode >= 300){
                    error(doc);
                    return;
                }

                if(!doc.isObject()){
                    QJsonObject obj;
                    obj["errorMessage"] = "Некорректный ответ от сервера";
                    error(QJsonDocument(doc));
                    return;
                }

                //В случае отсутствия ошибок
                success(doc);
            });
}

HttpClient::HttpClient(QObject *parent)
    :QObject(parent)
{ }


//Сервис авторизации---------------------------------------------
AuthorizationService::AuthorizationService(QString url, QObject *parent)
    :baseUrl_(url), QObject(parent)
{}

void AuthorizationService::authorizationUser(QString &login, QString &password)
{
    //Авторизация пользователя
    QJsonObject request;

    request["login"] = login;
    request["password"] = password;

    //Отправка запроса
    invoker_.postJson(QUrl(baseUrl_ + "/authorization"), request,
                      [this](const QJsonDocument& doc){
                          int userId;
                          QString login;
                          QString dateRegistration;
                          parseAuthorization(userId, login, dateRegistration, doc);
                          emit entryReady(userId, login, dateRegistration);
                      },
                      [this](const QJsonDocument& doc){
                          QString error = parseError(doc);
                          emit entryFailed(error);
                      });
}

void AuthorizationService::registrationUser(QString &login,
                                            QString &password)
{
    //Регистрация пользователя
    QJsonObject request;

    request["login"] = login;
    request["password"] = password;

    //Отправка запроса
    invoker_.postJson(QUrl(baseUrl_ + "/registration"), request,
                      [this](const QJsonDocument& doc){
                          int userId;
                          QString login;
                          QString dateRegistration;
                          parseAuthorization(userId, login, dateRegistration, doc);
                          emit registrationReady(userId, login, dateRegistration);
                      },
                      [this](const QJsonDocument& doc){
                          QString error = parseError(doc);
                          emit registrationFailed(error);
                      });
}

void AuthorizationService::parseAuthorization(int &userId,
                            QString &login, QString &date,
                                const QJsonDocument &doc)
{
    // Парсинг json, возврат в переменные полученные значеня
    QJsonObject obj = doc.object();
    userId = obj["userId"].toInt();
    login = obj["login"].toString();
    date = obj["dateRegistration"].toString();

    return;
}

QString AuthorizationService::parseError(const QJsonDocument &doc)
{
    //Парсинг json с сообщением ошибки
    QJsonObject obj = doc.object();
    QString error = obj["errorMessage"].toString();
    return error;
}


//Сервис теории---------------------------------------------
TheoryService::TheoryService(QString url, QObject *parent)
    : baseUrl_(url), QObject{parent}
{ }

void TheoryService::loadTheoryList(const int& userId)
{
    //Загрузка списка теории
    QJsonObject request;
    request["uid"] = userId;

    //Отправка запроса
    invoker_.postJson(QUrl(baseUrl_ + "/theorylist"), request,
                      [this](const QJsonDocument& doc){
                          emit theoryListReady(parseGetList(doc));
                      },
                      [this](const QJsonDocument &doc){
                          emit operationFailed(parseError(doc));
                      });
}

void TheoryService::changeComplete(int userId,
                                   int theoryId, bool newComplete)
{
    //Отметка о прочтении теории или ее удаление
    QJsonObject request;
    request["uid"] = userId;
    request["theoryId"] = theoryId;
    request["complete"] = newComplete;

    invoker_.postJson(QUrl(baseUrl_ + "/changeComplete"), request,
                      [this](const QJsonDocument& doc){
                          emit changeCompleteReady
                                (parseChangeComplete(doc));
                      },
                      [this](const QJsonDocument &doc){
                          emit operationFailed(parseError(doc));
                      });
}

QList<ModelItem *> TheoryService::parseGetList(const QJsonDocument &doc)
{
    //Парсинг json со списком теории
    QList<ModelItem*> result;
    QJsonObject obj = doc.object();
    for(auto it = obj.begin(); it != obj.end(); ++it){
        QString title = it.key();
        QJsonObject inner = it.value().toObject();
        int theoryId = inner["theoryId"].toInt();
        QString content = inner["content"].toString();
        bool isComplete = inner["complete"].toBool();
        QString url = inner["url"].toString();

        TheoryItem* item = new TheoryItem{
            theoryId,
            title,
            isComplete,
            content,
            url
        };
        result.append(item);
    }
    return result;
}

QString TheoryService::parseError(const QJsonDocument &doc)
{
    //Парсинг json с сообщениеи об ошибке
    QJsonObject obj = doc.object();
    QString error = obj["errorMessage"].toString();
    return error;
}

int TheoryService::parseChangeComplete(const QJsonDocument &doc)
{
    //Парсинг json при изменении статуса выполнения теории
    QJsonObject obj = doc.object();
    int result = obj["theoryId"].toInt();
    return result;
}

//Сервис собеседований---------------------------------------------
InterviewService::InterviewService(QString url, QObject *parent)
    :baseUrl_(url), QObject(parent)
{}

void InterviewService::loadInterviewList(const int &userId)
{
    //Загрузка списка собеседований
    QJsonObject request;
    request["uid"] = userId;

    invoker_.postJson(QUrl(baseUrl_ + "/interviewList"), request,
                      [this](const QJsonDocument& doc){
                          emit interviewListReady(parseGetList(doc));
                      },
                      [this](const QJsonDocument &doc){
                          emit operationFailed(parseError(doc));
                      });
}

void InterviewService::requestRandomQuestion()
{
    //Запрос рандомного вопроса
    QJsonObject request;
    invoker_.postJson(QUrl(baseUrl_ + "/randomQuestion"), request,
                      [this](const QJsonDocument& doc) {
                          QJsonObject obj = doc.object();
                          QVariantMap map;
                          map["questionId"] = obj["questionId"].toInt();
                          map["text"] = obj["text"].toString();
                          map["type"] = obj["type"].toString();
                          map["answers"] = obj["answers"].toArray().toVariantList();
                          map["correctAnswer"] =
                              obj["correctAnswer"].toArray().toVariantList();
                          map["interviewId"] = obj["interviewId"].toInt();
                          emit randomQuestionReady(map);
                      },
                      [this](const QJsonDocument& doc) {
                          QString error = parseError(doc);
                          emit randomQuestionFailed(error);
                      });
}

void InterviewService::changeComplete(int userId, int interviewId, int newComplete)
{
    //Измениение статуса выполения собеседования
    QJsonObject request;
    request["uid"] = userId;
    request["interviewId"] = interviewId;
    request["complete"] = newComplete;

    invoker_.postJson(QUrl(baseUrl_ + "/changeComplete"), request,
                      [this](const QJsonDocument& doc){
                          emit changeCompleteReady(parseChangeComplete(doc));
                      },
                      [this](const QJsonDocument &doc){
                          emit operationFailed(parseError(doc));
                      });
}

QList<ModelItem *> InterviewService::parseGetList(const QJsonDocument &doc)
{
    //Парсинг json со списком собеседований
    QList<ModelItem*> result;
    QJsonObject obj = doc.object();
    for(auto it = obj.begin(); it != obj.end(); ++it){
        QString title = it.key();
        QJsonObject inner = it.value().toObject();
        int interviewId = inner["interviewId"].toInt();
        QString content = inner["content"].toString();
        int isComplete = inner["complete"].toInt();
        QString url = inner["url"].toString();

        QVector<int> correctAnsers;
        QJsonArray arr = inner["correctAnswers"].toArray();
        for (const QJsonValue &val : arr) {
            if (val.isDouble()) {
                correctAnsers.push_back(val.toInt());
            }
        }

        InterviewItem* item = new InterviewItem{
            interviewId,
            title,
            isComplete,
            content,
            url
        };
        result.append(item);
    }
    return result;
}

QString InterviewService::parseError(const QJsonDocument &doc)
{
    //Парсинг json с сообщением об ошибке
    QJsonObject obj = doc.object();
    QString error = obj["errorMessage"].toString();
    return error;
}

int InterviewService::parseChangeComplete(const QJsonDocument &doc)
{
    //Парсинг json при изменении статуса выполнения собеседования
    QJsonObject obj = doc.object();
    int result = obj["interviewId"].toInt();
    return result;
}
