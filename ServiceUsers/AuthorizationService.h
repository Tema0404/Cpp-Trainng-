#ifndef AUTHORIZATIONSERVICE_H
#define AUTHORIZATIONSERVICE_H

#include <QObject>
#include <QRegularExpression>
#include <QCryptographicHash>
#include <QPasswordDigestor>
#include "StructuresData.h"
#include "DataBaseController.h"

class AuthorizationService : public QObject
{
    Q_OBJECT
private:
    bool regularEpression(QString regular, QString str);
    AuthResult checkErrorsDataBase(userData& data);
public:
    explicit AuthorizationService(QObject *parent = nullptr);
    AuthResult authorizeUser(const QString& login, const QString& password);
    AuthResult registrationUser(const QString& login, const QString& password);
private:
    QString hashPassword(QString password);
    DataBaseController bdController_;
};

#endif // AUTHORIZATIONSERVICE_H
