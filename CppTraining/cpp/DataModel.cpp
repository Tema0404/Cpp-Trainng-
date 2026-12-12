#include "DataModel.h"

// Модель пользователя----------------------------------------
UserModel::UserModel(AuthorizationService *service, QObject *parent)
    :service_(service), QObject(parent)
{
    // Успешный вход
    connect(service_,
            &AuthorizationService::entryReady,
            this,
            [this](int userId, QString login, QString date){
                qDebug() << "Успешный вход";
                updateUser(userId, login, date);
                emit entrySuccess();
            });

    // Не успешный вход
    connect(service_,
            &AuthorizationService::entryFailed,
            this,
            [this](const QString& error){
                qDebug() << "НЕ успешный вход";
                emit entryFailed(error);
            });

    // Успешная регистрация
    connect(service_,
            &AuthorizationService::registrationReady,
            this,
            [this](int userId, QString login, QString date){
                updateUser(userId, login, date);
                emit registrationSuccess();
            });

    // Не успешная регистрация
    connect(service_,
            &AuthorizationService::registrationFailed,
            this,
            [this](QString error){
                emit registrationFailed(error);
            });
}

void UserModel::updateUser(const int &userId,
                           QString &login, QString &date)
{
    // Обновление данных пользователя
    if (userId_ != userId)
    {
        userId_ = userId;
        emit userIdChanged();
    }

    if (login_ != login)
    {
        login_ = login;
        emit loginChanged();
    }

    if (dateRegistration_ != date)
    {
        dateRegistration_ = date;
        emit dateRegistrationChanged();
    }
}

void UserModel::userEntry(QString login, QString password)
{
    // Вход пользователя
    service_->authorizationUser(login, password);
}

void UserModel::userRegistration(QString login, QString password)
{
    // Регистрация польозвателя
    service_->registrationUser(login, password);
}

// Модель для списков----------------------------------------
ListModel::~ListModel()
{
    // Очистка памяти
    qDeleteAll(itemList_);
    itemList_.clear();
}

ListModel::ListModel(QObject *parent)
    : QAbstractListModel{parent}
{}

int ListModel::rowCount(const QModelIndex &parent) const
{
    // Количество записей в списке - метод базового класса
    Q_UNUSED(parent);
    return itemList_.length();
}

QVariant ListModel::data(const QModelIndex &index, int role) const
{
    // Возврат данных ролей
    if(index.isValid() && index.row() >= 0
        && index.row() < itemList_.length()){
        ModelItem* theoryItem = itemList_[index.row()];

        switch((Role) role){
        case ItemTitleRole:
            return theoryItem->title();
        case ItemCompleteRole:
            return theoryItem->isComplete();
        case ItemTheoryRole:
            return theoryItem->content();
        }
    }
    return {};
}

QHash<int, QByteArray> ListModel::roleNames() const
{
    // Определение ролей
    QHash<int, QByteArray> result;

    result[ItemTitleRole] = "itemTitle";
    result[ItemCompleteRole] = "itemComplete";
    result[ItemTheoryRole] = "itemContent";

    return result;
}

int ListModel::rowCount() const
{
    // Количество записей в списке - для удобства
    return itemList_.length();
}

int ListModel::numComplete() const
{
    // Количество выполненных компонентов
    return itemComplete_;
}

void ListModel::setComplete(int index, int complete)
{
    // Установка значения выполнения компонента
    if(index < 0 || index >= itemList_.size())
        return;
    itemList_[index]->setIsComplete(complete);


    if(complete)
        itemComplete_++;
    else
        itemComplete_--;

    emit dataChanged(this->index(index), this->index(index));
    emit numCompleteChanged();
    return;
}

ModelItem* ListModel::getItem(const int index) const
{
    // Возврат элемента по индексу
    return itemList_[index];
}

// Модель теории----------------------------------------
TheoryModel::TheoryModel(UserModel* user,
                         TheoryService* service, QObject *parent)
    : user_(user), service_(service), ListModel(parent)
{

    // Список теории загружен
    connect(service_,
            &TheoryService::theoryListReady,
            this,
            &TheoryModel::updateItems);
}

QVariant TheoryModel::data(const QModelIndex &index, int role) const
{
    // Получение данных ролей
    if(index.isValid() && index.row() >= 0 && index.row() < this->rowCount()){
        TheoryItem* theoryItem =
            static_cast<TheoryItem*>(this->getItem(index.row()));

        switch((Role) role){
        case ItemTitleRole:
            return theoryItem->title();
        case ItemCompleteRole:
            return theoryItem->isComplete();
        case ItemTheoryRole:
            return theoryItem->content();
        case ItemUrlRole:
            return theoryItem->url();
        }
    }
    return {};
}

QHash<int, QByteArray> TheoryModel::roleNames() const
{
    // Определение ролей
    QHash<int, QByteArray> result;

    result[ItemTitleRole] = "itemTitle";
    result[ItemCompleteRole] = "itemComplete";
    result[ItemTheoryRole] = "itemContent";
    result[ItemUrlRole] = "itemUrl";

    return result;
}

void TheoryModel::loadTheoryList()
{
    // Загрузка списка теории
    int userId = user_->userId();
    service_->loadTheoryList(userId);
}

void TheoryModel::setComplete(int index, int complete)
{
    // Смена значения выполненности компонента
    if (index < 0 || index >= itemList_.size())
        return;

    ModelItem* item = itemList_[index];
    const bool newValue = static_cast<bool>(complete);
    const bool oldValue = item->isComplete();

    if (oldValue == newValue)
        return;

    item->setIsComplete(newValue);

    if (newValue)
        itemComplete_++;
    else
        itemComplete_--;

    emit dataChanged(this->index(index), this->index(index));
    emit numCompleteChanged();

    service_->changeComplete(
        user_->userId(),
        item->id(),
        newValue
        );
}

void TheoryModel::updateItems(const QList<ModelItem *> &newItems)
{
    // Обновление элементов
    qDeleteAll(itemList_);
    itemList_.clear();

    itemList_ = newItems;

    itemComplete_ = 0;
    for(ModelItem* item: itemList_){
        if(item->isComplete()){
            itemComplete_++;
        }
    }

    beginResetModel();
    endResetModel();

    emit rowCountChanged();
    emit numCompleteChanged();
}

// Модель собеседований----------------------------------------
InterviewModel::InterviewModel(UserModel *user,
                               InterviewService *service, QObject *parent)
    : user_(user), service_(service), ListModel(parent) {

    // Загрузка списка собеседований
    connect(service_,
            &InterviewService::interviewListReady,
            this,
            &InterviewModel::updateItems);
}

void InterviewModel::setComplete(int index, int percent)
{
    // Установка значения выполнения
    if(index < 0 || index >= itemList_.size())
        return;

    auto *item = itemList_[index];

    bool wasCompleted = item->isComplete() > 0;
    bool nowCompleted = percent > 0;

    item->setIsComplete(percent);

    if(!wasCompleted && nowCompleted)
        ++itemComplete_;
    else if(wasCompleted && !nowCompleted)
        --itemComplete_;

    emit dataChanged(this->index(index), this->index(index));
    emit numCompleteChanged();
}

QVariant InterviewModel::data(const QModelIndex &index, int role) const
{
    // Получение данных ролей
    if(index.isValid() && index.row() >= 0
        && index.row() < this->rowCount()){

        TheoryItem* theoryItem =
            static_cast<TheoryItem*>(this->getItem(index.row()));

        switch((Role) role){
        case ItemTitleRole:
            return theoryItem->title();
        case ItemCompleteRole:
            return theoryItem->isComplete();
        case ItemInterviewRole:
            return theoryItem->content();
        case ItemUrlRole:
            return theoryItem->url();
        }
    }
    return {};
}

QHash<int, QByteArray> InterviewModel::roleNames() const
{
    // Определение ролей
    QHash<int, QByteArray> result;

    result[ItemTitleRole] = "itemTitle";
    result[ItemCompleteRole] = "itemComplete";
    result[ItemInterviewRole] = "itemContent";
    result[ItemUrlRole] = "itemUrl";

    return result;
}

QList<ModelItem *> InterviewModel::itemList() const
{
    // Возврат списка собеседований
    return this->itemList_;
}

void InterviewModel::loadInterviewList()
{
    // Загрузка списка собеседований
    int userId = user_->userId();
    service_->loadInterviewList(userId);
}

void InterviewModel::checkAnswers(int interwievId, const QVariantList& answers)
{
    // Проверка ответа
    if (interwievId < 0 || interwievId >= itemList_.size()) {
        emit errorOccurred("Invalid interview index");
        return;
    }
    InterviewItem* interview =
        static_cast<InterviewItem*>(itemList_[interwievId]);
    const QVector<QuestionItem*>& questions = interview->questions();

    int correctCount = 0;
    for (const QVariant& answerVariant : answers) {
        QVariantMap answerMap = answerVariant.toMap();
        int qIndex = answerMap["questionId"].toInt();
        QVariant userAnswer = answerMap["userAnswer"];

        QuestionItem* qItem = questions[qIndex];
        qItem->setUserAnswer(userAnswer);

        QVariant correct = qItem->correctAnswer();
        bool ok = false;
        QString type = qItem->type();
        if (type == "single") {
            ok = (userAnswer.toInt() == correct.toInt());
        } else if (type == "multiple") {
            QSet<int> userSet;
            for (const QVariant& v : userAnswer.toList()) {
                userSet.insert(v.toInt());
            }
            QSet<int> correctSet;
            for (const QVariant& v : correct.toList()) {
                correctSet.insert(v.toInt());
            }
            ok = (userSet == correctSet);
        } else if (type == "text") {
            ok = (userAnswer.toString().trimmed()
                      .compare(correct.toString().trimmed(), Qt::CaseInsensitive) == 0);
        }
        if (ok) correctCount++;
    }
    int old_percent = interview->isComplete();
    int percent = (questions.isEmpty()) ? 0 : (correctCount * 100 / questions.size());
    if(percent > 0 && old_percent < percent){
        interview->setIsComplete(percent);
        recalculateComplete();
        emit dataChanged(index(interwievId), index(interwievId));
        service_->changeComplete(user_->userId(), interview->id(), percent);
    }
    emit resultReady(interwievId, correctCount, questions.size(), percent);
}


void InterviewModel::updateItems(const QList<ModelItem *> &newItems)
{
    // Обновление компонентов
    qDeleteAll(itemList_);
    itemList_.clear();

    itemList_ = newItems;

    itemComplete_ = 0;
    for(ModelItem* item: itemList_){
        if(item->isComplete() > 0){
            itemComplete_++;
        }
    }

    beginResetModel();
    endResetModel();

    emit rowCountChanged();
    emit numCompleteChanged();
}

void InterviewModel::recalculateComplete()
{
    // Пересчет выполненных элементов
    int count = 0;

    for (ModelItem *item : itemList_) {
        if (item->isComplete() > 0)
            ++count;
    }

    if (count != itemComplete_) {
        itemComplete_ = count;
        emit numCompleteChanged();
    }
}

// Модель тренажера----------------------------------------
TrainingModel::TrainingModel(InterviewService *service, QObject *parent)
    : QObject(parent), service_(service)
{

    // Вопрос загружен
    connect(service_, &InterviewService::randomQuestionReady,
            this, [this](const QVariantMap& data) {
                emit questionReady(data["text"].toString(), data);
            });

    // Вопрос не загружен
    connect(service_, &InterviewService::randomQuestionFailed,
            this, &TrainingModel::errorOccurred);
}

void TrainingModel::fetchRandomQuestion()
{
    // Запрос радомного вопроса
    service_->requestRandomQuestion();
}

// Модель статистики----------------------------------------
StatisticModel::StatisticModel(UserModel* user,
                               InterviewModel *interview, QObject *parent)
    : user_(user), interviewModel_(interview), QObject(parent)
{}

QString StatisticModel::interviewComplete() const
{
    // Количество пройденных собеседований
    int number = interviewModel_->numComplete();
    return QString::number(number);
}

QString StatisticModel::interviewBest() const
{
    // Название собеседования с лучшим результатом
    auto items = interviewModel_->itemList();
    int best_percent = -1;
    int best_index = -1;
    for(int i = 0; i < items.size(); i++){
        int percent = items[i]->isComplete();
        if(percent > best_percent){
            best_percent = percent;
            best_index = i;
        }
    }

    if(best_index == -1 || best_percent < 1){
        return "Не найдено";
    }

    ModelItem* bestItem = items[best_index];
    return bestItem ? bestItem->title() : "";

}

QString StatisticModel::interviewBad() const
{
    // Название интервью с худшим результатом
    int complete = interviewModel_->numComplete();
    if(complete < 2){
        return "Не достаточно данных для статистики";
    }
    auto items = interviewModel_->itemList();
    int bad_percent = 101;
    int bad_index = -1;
    for(int i = 0; i < items.size(); i++){
        int percent = items[i]->isComplete();
        if(percent < bad_percent && percent > 0){
            bad_percent = percent;
            bad_index = i;
        }
    }

    if(bad_index == -1 || bad_percent > 100){
        return "Не найдено";
    }

    ModelItem* badItem = items[bad_index];
    return badItem ? badItem->title() : "";
}

QString StatisticModel::accountLogin() const
{
    // Логин пользователя
    return user_->login();
}

QString StatisticModel::accountDate() const
{
    // Дата регистрации пользователя
    return user_->dateRegistration();
}
