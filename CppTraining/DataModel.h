#ifndef DATAMODEL_H
#define DATAMODEL_H

#include <QAbstractListModel>
#include <QObject>
#include <QList>
#include <QRandomGenerator>
#include "ModelItem.h"
#include "ApiGateway.h"

//Модель пользователя
class UserModel: public QObject{
    Q_OBJECT
    Q_PROPERTY(int userId READ userId NOTIFY userIdChanged);
    Q_PROPERTY(QString login READ login NOTIFY loginChanged);
    Q_PROPERTY(QString dateRegistration READ dateRegistration NOTIFY dateRegistrationChanged);
public:
    explicit UserModel(AuthorizationService* service, QObject* parent = nullptr);

    Q_INVOKABLE void userEntry(QString login, QString password);
    Q_INVOKABLE void userRegistration(QString login, QString password);

    int userId() const {return userId_;};
    Q_INVOKABLE QString login() const {return login_;};
    QString dateRegistration() const {return dateRegistration_;};
signals:
    void userIdChanged();
    void loginChanged();
    void dateRegistrationChanged();

    void entrySuccess();
    void entryFailed(QString error);

    void registrationSuccess();
    void registrationFailed(QString error);
public slots:
    void updateUser(const int& userId, QString& login, QString& date);
private:
    int userId_ = -1;
    QString login_;
    QString dateRegistration_;
    AuthorizationService* service_;
};


//Модель для списков
class ListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int rowCount READ rowCount NOTIFY rowCountChanged)
    Q_PROPERTY(int numComplete READ numComplete NOTIFY numCompleteChanged)
public:
    ~ListModel();
    enum Role{
        ItemTitleRole = Qt::UserRole + 1,
        ItemCompleteRole,
        ItemTheoryRole
    };
    explicit ListModel(QObject *parent = nullptr);

    virtual int rowCount(const QModelIndex &parent) const override;
    virtual QVariant data(const QModelIndex &index, int role) const override;
    virtual QHash<int, QByteArray> roleNames() const override;

    int rowCount() const;
    int numComplete() const;
    virtual Q_INVOKABLE void setComplete(int index, int complete);

    ModelItem* getItem(const int index) const;
signals:
    void rowCountChanged();
    void numCompleteChanged();
protected:
    QList<ModelItem*> itemList_;
    int itemComplete_ = 0;
};

//Модель теории
class TheoryModel : public ListModel
{
    Q_OBJECT
public:
    enum Role{
        ItemTitleRole = Qt::UserRole + 1,
        ItemCompleteRole,
        ItemTheoryRole,
        ItemUrlRole
    };
    explicit TheoryModel(UserModel* user, TheoryService* service, QObject *parent = nullptr);

    virtual QVariant data (const QModelIndex &index, int role) const override;
    virtual QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void loadTheoryList();
    virtual Q_INVOKABLE void setComplete(int index, int complete) override;
public slots:
    void updateItems(const QList<ModelItem*>& newItems);
private:
    UserModel* user_;
    TheoryService* service_;
};

//Модель собеседований
class InterviewModel: public ListModel{
    Q_OBJECT
    public:
        enum Role {
            ItemTitleRole = TheoryModel::ItemUrlRole + 1,
            ItemCompleteRole,
            ItemInterviewRole,
            ItemUrlRole
        };

    explicit InterviewModel(UserModel* user, InterviewService* service, QObject *parent = nullptr);
    virtual Q_INVOKABLE void setComplete(int index, int percent) override;
    virtual QVariant data (const QModelIndex &index, int role) const override;
    virtual QHash<int, QByteArray> roleNames() const override;
    QList<ModelItem*> itemList() const;
    Q_INVOKABLE void loadInterviewList();
    Q_INVOKABLE void checkAnswers(int interwievId, const QVariantList& answers);
signals:
    void resultReady(int interviewIndex, int correctCount, int totalCount, int percent);
    void errorOccurred(const QString& errorMessage);
public slots:
    void updateItems(const QList<ModelItem*>& newItems);
private:
    void recalculateComplete();
    UserModel* user_;
    InterviewService* service_;
};

//Модель тренажера
class TrainingModel: public QObject{
    Q_OBJECT
public:
    explicit TrainingModel(InterviewService* service, QObject* parent);
    Q_INVOKABLE void fetchRandomQuestion();
signals:
    void questionReady(const QString& text, const QVariantMap& fullData);
    void errorOccurred(const QString& error);
private:
    InterviewService* service_;
};

//Модель статистики
class StatisticModel: public QObject{
    Q_OBJECT
public:
    explicit StatisticModel(UserModel* user_, InterviewModel*, QObject* parent = nullptr);
    Q_INVOKABLE QString interviewComplete() const;
    Q_INVOKABLE QString interviewBest() const;
    Q_INVOKABLE QString interviewBad() const;

    Q_INVOKABLE QString accountLogin() const;
    Q_INVOKABLE QString accountDate() const;
private:
    UserModel* user_;
    InterviewModel* interviewModel_;
};

#endif // DATAMODEL_H
