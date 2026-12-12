#ifndef STRUCTURESDATA_H
#define STRUCTURESDATA_H

#include <QJsonObject>
#include <QString>

enum class DbErrorCode{
    NoError,
    UserNotFound,
    QueryExecutionFailed,
    LoginIsBusy
};
struct userData{
    int userId = -1;
    QString login;
    QString dateRegistration;
    DbErrorCode error = DbErrorCode::NoError;
    // QString errorMessage;
};

struct AuthResult{
    bool success = false;
    int httpStatusCode = 500;
    QJsonObject data;
    QString errorMessage;
};

#endif // STRUCTURESDATA_H
