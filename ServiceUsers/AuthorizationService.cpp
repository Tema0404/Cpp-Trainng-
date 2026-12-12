#include "AuthorizationService.h"

bool AuthorizationService::regularEpression(QString regular, QString str)
{
    //Проверка на совпадение регулярного выражения.
    //Принимает строку с рег. выражением, строку для проверки

    QRegularExpression re(regular);
    QRegularExpressionMatch match = re.match(str);
    if(match.hasMatch()){
        return true;
    }
    return false;
}

AuthResult AuthorizationService::checkErrorsDataBase(userData& data)
{
    //Обработка ошибок БД
    //Возвращает структуру AuthResult с корректными данными,
    // Либо с сообщением об ошибке

    AuthResult result;
    switch(data.error){
    case DbErrorCode::QueryExecutionFailed:
        qDebug() << "Сервис:" << "Не удалось обратьться к БД";
        result.data["errorMessage"] = "Неизвестная ошибка";
        result.httpStatusCode = 500;
        return result;
    case DbErrorCode::UserNotFound:
        qDebug() << "Сервис:" << "Пользователь не найден";
        result.data["errorMessage"] = "Пользователь не найден";
        result.httpStatusCode = 404;
        return result;
    case DbErrorCode::LoginIsBusy:
        qDebug() << "Логин занят";
        result.data["errorMessage"] = "Логин занят";
        result.httpStatusCode = 409;
        return result;
    case DbErrorCode::NoError:
        qDebug() << "Сервис:" << "Пользователь найден";
        result.success = true;
        result.httpStatusCode = 200;
        result.data["userId"] = data.userId;
        result.data["login"] = data.login;
        result.data["dateRegistration"] = data.dateRegistration;
        return result;
    default:
        qDebug() << "Сервис:" << "Неизвестная ошибка";
        result.data["errorMessage"] = "Неизвестная ошибка";
        result.httpStatusCode = 500;
        return result;
    }
}

AuthorizationService::AuthorizationService(QObject *parent)
    : QObject{parent}
{}

AuthResult AuthorizationService::authorizeUser(const QString &login,
                                               const QString &password)
{
    //Вход пользователя

    AuthResult result;
    result.success = false;
    QString hash_password = hashPassword(password);
    userData data = bdController_.getUserData(login, hash_password);

    //Проверка ошибок при обращении к БД
    result = checkErrorsDataBase(data);
    return result;
}

AuthResult AuthorizationService::registrationUser(const QString &login,
                                                  const QString &password)
{
    //Регистрация пользователя

    AuthResult result;
    result.success = false;

    //Валидация логина
    if(login.size() < 5 || login.size() > 10){
        result.httpStatusCode = 400;
        result.data["errorMessage"] =
            "Длина логина должна быть от 5 до 10 символов";
        return result;
    }
    if(!regularEpression(R"(^(?=.*[A-Za-z])[A-Za-z0-9]+$)", login)){
        result.httpStatusCode = 400;
        result.data["errorMessage"] =
            "Логин должен содержать латинские буквы и может содержать цифры";
        return result;
    }
     //Валидация пароля
    if(password.size() < 8 || password.size() > 18){
        result.httpStatusCode = 400;
        result.data["errorMessage"] =
            "Длина пароля должна быть от 8 до 18 символов";
        return result;
    }
    if(!regularEpression("\\d", password)){
        result.httpStatusCode = 400;
        result.data["errorMessage"] =
            "Пароль должен содержать цифры";
        return result;
    }
    if(!regularEpression(R"(^[A-Za-z0-9!@#$%^&*+$]+$)", password)){
        result.httpStatusCode = 400;
        result.data["errorMessage"] =
            "Пароль содержит недопустимые символы";
        return result;
    }

    QString hash_password = hashPassword(password);
    userData data = bdController_.registartionUser(
        login, hash_password);

    //Проверка ошибок БД
    result = checkErrorsDataBase(data);

    return result;
}

QString AuthorizationService::hashPassword(QString password)
{
    //хеширование пароля
    //Принимает строку, возвращает хешированную строку

    const QByteArray SALT = "SaltForPassword";
    const int NUM_ITERATIONS = 10000;
    const int LENGTH_HASH = 32;

    QByteArray hash = QPasswordDigestor::deriveKeyPbkdf2(
        QCryptographicHash::Sha256,
        password.toUtf8(),
        SALT,
        NUM_ITERATIONS,
        LENGTH_HASH);

    QString result = QString::fromLatin1(hash.toHex());
    return result;
}
