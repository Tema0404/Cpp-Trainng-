#ifndef APIGATEWAY_H
#define APIGATEWAY_H

#include <QHttpServer>
#include <QObject>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QTimer>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkReply>
#include <QPasswordDigestor>
#include "ModelItem.h"

//Клиент для обработки всех запросов
class HttpClient: public QObject {
    Q_OBJECT
public:
    explicit HttpClient(QObject* parent = nullptr);
    void postJson(
        const QUrl& url,
        const QJsonObject& requestData,
        std::function<void(const QJsonDocument&)> success,
        std::function<void(const QJsonDocument&)> error);
private:
    QNetworkAccessManager manager_;
};


//Сервис авторизации
class AuthorizationService: public QObject{
    Q_OBJECT
public:
    explicit AuthorizationService(QString url, QObject* parent = nullptr);
    void authorizationUser(QString& login, QString& password);
    void registrationUser(QString& login, QString& password);
    QString errorString() const {return errorString_;};
signals:
    void entryReady(int userId, const QString& login, const QString& date);
    void registrationReady(int userId, const QString& login, const QString& date);

    void entryFailed(const QString& error);
    void registrationFailed(const QString& error);
private:
    void parseAuthorization(int& userId, QString& login, QString& date, const QJsonDocument& doc);
    QString parseError(const QJsonDocument& doc);
    QString baseUrl_;
    HttpClient invoker_;
    QString errorString_ = "";
};


//Сервис теории
class TheoryService : public QObject
{
    Q_OBJECT
public:
    explicit TheoryService(QString url, QObject *parent = nullptr);
    Q_INVOKABLE void loadTheoryList(const int& userId);
    void changeComplete(int userId, int theoryId, bool newComplete);
signals:
    void theoryListReady(const QList<ModelItem*>& items);
    void changeCompleteReady(const int& theoryId);
    void operationFailed(const QString& error);
private:
    QList<ModelItem*> parseGetList(const QJsonDocument& doc);
    QString parseError(const QJsonDocument& doc);
    int parseChangeComplete(const QJsonDocument& doc);
    QString baseUrl_;
    HttpClient invoker_;
};


//Сервис собеседований
class InterviewService: public QObject{
    Q_OBJECT
public:
    explicit InterviewService(QString url, QObject *parent = nullptr);
    Q_INVOKABLE void loadInterviewList(const int& userId);
    Q_INVOKABLE void requestRandomQuestion();
    void changeComplete(int userId, int interviewId, int newComplete);
signals:
    void interviewListReady(const QList<ModelItem*>& items);
    void changeCompleteReady(const int& theoryId);
    void operationFailed(const QString& error);

    void randomQuestionReady(const QVariantMap& questionData);
    void randomQuestionFailed(const QString& error);
private:
    QList<ModelItem*> parseGetList(const QJsonDocument& doc);
    QString parseError(const QJsonDocument& doc);
    int parseChangeComplete(const QJsonDocument& doc);
    QString baseUrl_;
    HttpClient invoker_;
};

#endif // APIGATEWAY_H
