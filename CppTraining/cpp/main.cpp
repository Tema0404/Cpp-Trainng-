#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QObject>
#include "ApiGateway.h"
#include "DataModel.h"
#include <QUrl>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    AuthorizationService authorizationService("http://127.0.0.1:8071", &app);

    //Создание модели пользователя
    UserModel* userModel =
        new UserModel(&authorizationService, &app);
    qmlRegisterSingletonInstance("com.UserModel", 1, 0, "UserModel", userModel);

    //Создание модели теории
    TheoryService theoryService("http://127.0.0.1:8072", &app);
    TheoryModel *theoryModel =
        new TheoryModel(userModel, &theoryService, &app);
    qmlRegisterSingletonInstance("com.TheoryModel", 1, 0, "TheoryModel", theoryModel);
    QObject::connect(&theoryService, &TheoryService::operationFailed,
                     theoryModel, [&](const QString& error){
        qDebug() << error;
    });

    //Создание модели собеседования
    InterviewService interviewService("http://127.0.0.1:8073", &app);
    InterviewModel *interviewModel =
        new InterviewModel(userModel, &interviewService, &app);
    qmlRegisterSingletonInstance("com.InterviewModel", 1, 0, "InterviewModel", interviewModel);
    QObject::connect(&interviewService, &InterviewService::operationFailed,
                     interviewModel, [&](const QString& error){
        qDebug() << error;
    });

    //Создание модели тренажера
    TrainingModel *trainingModel =
        new TrainingModel(&interviewService, &app);
    qmlRegisterSingletonInstance("com.TrainingModel", 1, 0, "TrainingModel", trainingModel);

    //Создание модели статистики
    StatisticModel* statisticModel =
        new StatisticModel(userModel, interviewModel, &app);
    qmlRegisterSingletonInstance("com.StatisticModel", 1, 0, "StatisticModel", statisticModel);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("Cpp_Training", "Main");

    return app.exec();
}
