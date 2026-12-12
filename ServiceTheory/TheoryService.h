#ifndef THEORYSERVICE_H
#define THEORYSERVICE_H

#include <QObject>
#include "DataBaseController.h"
#include "StructuresData.h"

class TheoryService : public QObject
{
    Q_OBJECT
private:
public:
    explicit TheoryService(QObject *parent = nullptr);
    TheoryResult getTheoryList(int userId);
    CompleteChangeResult changeCompleteTheory(int userId, int theoryId, bool newComplete);
private:
    DataBaseController bdController_;
};

#endif // THEORYSERVICE_H
