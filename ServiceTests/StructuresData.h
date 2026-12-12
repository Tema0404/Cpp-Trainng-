#ifndef STRUCTURESDATA_H
#define STRUCTURESDATA_H

#include <QList>
#include <QString>

enum class DbErrorCode {
    NoError,
    QueryExecutionFailed
};

struct TestItem {
    int interviewId;
    QString title;
    QString content;
    int complete;
    QString url;
};

struct TestsList {
    QList<TestItem> list;
    DbErrorCode error;
};

#endif // STRUCTURESDATA_H
