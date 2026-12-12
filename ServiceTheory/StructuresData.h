    #ifndef STRUCTURESDATA_H
    #define STRUCTURESDATA_H

    #include <QJsonObject>
    #include <QList>
    #include <QString>
    #include <QSet>

    enum class DbErrorCode{
        NoError,
        TheoryNotFound,
        UserNotFound,
        QueryExecutionFailed,
        CompleteNotFound
    };
    struct Theory{
        int theoryId;
        QString title;
        QString content;
        QString url;
        bool isComplete;
    };
    struct TheoryList{
        QList<Theory> list;
        DbErrorCode error;
    };
    struct TheoryComplete{
        int uid;
        QSet<int> completeTheory;
        DbErrorCode error;
    };

    struct TheoryResult{
        bool success;
        int httpStatusCode;
        QJsonObject data;
        QString errorMessage;
    };
    struct CompleteChangeResult{
        bool success;
        int httpStatusCode;
        QJsonObject newComplete;
        QString errorMessage;
    };

    #endif // STRUCTURESDATA_H
