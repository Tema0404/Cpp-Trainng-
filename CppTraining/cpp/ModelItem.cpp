#include "ModelItem.h"

//Базовый класс модели-------------------------------------------------
ModelItem::ModelItem(const int id, QObject *parent)
    : id_(id), QObject{parent}
{}

ModelItem::ModelItem(const int id, QString title, int isComplete, QString content)
    : id_(id), title_(title), isComplete_(isComplete), content_(content)
{}

QString ModelItem::title() const
{
    //Возврат заголовка
    return title_;
}

void ModelItem::setTitle(const QString &newTitle)
{
    //Установка заголовка
    if(title_ == newTitle)
        return;

    title_ = newTitle;
    emit titleChanged();
}

int ModelItem::isComplete() const
{
    //Возврат свойства выполненности
    return isComplete_;
}

void ModelItem::setIsComplete(const int &newComplete)
{
    //Установка значения выполненности
    if(isComplete_ == newComplete)
        return;
    isComplete_ = newComplete;
    emit isCompleteChanged();
}
QString ModelItem::content() const {
    //Возврат контента
    return content_;
}

void ModelItem::setContent(const QString &newContent)
{
    //Установка контента
    if(content_ == newContent)
        return;
    content_ = newContent;
    emit contentChanged();
}

int ModelItem::id() const
{
    //Возврат id
    return id_;
}

//Компонент теории-------------------------------------------------
TheoryItem::TheoryItem(const int id, QObject *parent)
    : ModelItem(id, parent)
{ }

TheoryItem::TheoryItem(const int id, QString title, int isCompleted, QString theory, QString url)
    : ModelItem(id, title, isCompleted, theory), url_(url)
{ }

QString TheoryItem::url() const
{
    //Возврат url
    return url_;
}

void TheoryItem::setUrl(const QString &newUrl)
{
    //Установка url
    if(url_ == newUrl)
        return;
    url_ = newUrl;
    emit urlChanged();
}


//Класс конкретного вопроса-------------------------------------------------
QuestionItem::QuestionItem(QObject *parent)
    : QObject(parent)
{}

int QuestionItem::id() const {return id_;}

void QuestionItem::setId(const int id)
{
    if(id_ != id){
        id_ = id;
    }
    return;
}

QString QuestionItem::text() const {return text_;}

void QuestionItem::setText(const QString &text)
{
    if(text_ != text){
        text_ = text;
        emit textChanged();
    }
    return;
}

QString QuestionItem::type() const {return type_;}

void QuestionItem::setType(const QString &type)
{
    if(type_ != type){
        type_ = type;
        emit typeChanged();
    }
    return;
}

QStringList QuestionItem::answers() const {return answers_;}

void QuestionItem::setAnswers(const QStringList &answers)
{
    if(answers_ != answers){
        answers_ = answers;
        emit answersChanged();
    }
    return;
}

QVariant QuestionItem::correctAnswer() const {return correctAnswer_;}

void QuestionItem::setCorrectAnswer(const QVariant &correctAnswer)
{
    if(correctAnswer_ != correctAnswer){
        correctAnswer_ = correctAnswer;
        emit correctAnswerChanged();
    }
    return;
}

QVariant QuestionItem::userAnswer() const {return userAnswer_;}

void QuestionItem::setUserAnswer(const QVariant &userAnswer)
{
    if(userAnswer_ != userAnswer){
        userAnswer_ = userAnswer;
        emit userAnswerChanged();
    }
    return;
}

//Компонент собеседования-------------------------------------------------
InterviewItem::InterviewItem(const int id, QObject *parent)
 : ModelItem(id, parent)
{}

InterviewItem::InterviewItem(const int id, QString title, int isCompleted, QString question,  QString url)
    : ModelItem(id, title, isCompleted, question), url_(url)
{
    //Парсинг вопросов из вида json
    parseJsonQuestions(question);
}

QString InterviewItem::url() const
{
    //Возврат url
    return url_;
}

void InterviewItem::setUrl(const QString &newUrl)
{
    //Установка url
    if(url_ == newUrl)
        return;
    url_ = newUrl;
    emit urlChanged();
}

QVector<QuestionItem *> InterviewItem::questions()
{
    //Возврат вектора вопросов
    return questions_;
}

void InterviewItem::parseJsonQuestions(const QString &jsonString)
{
    //Парсинг вопросов из json
    QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8());
    if (doc.isNull() || !doc.isObject()) {
        qWarning() << "Invalid JSON for InterviewItem";
        return;
    }

    QJsonObject obj = doc.object();
    QJsonArray questionsArray = obj["questions"].toArray();

    for (const QJsonValue& val : questionsArray) {
        QJsonObject qObj = val.toObject();
        QuestionItem* qItem = new QuestionItem(this);

        // Базовые поля
        qItem->setId(qObj["questionId"].toInt());
        qItem->setText(qObj["text"].toString());
        qItem->setType(qObj["type"].toString());

        // Список ответов
        QJsonArray answersArray = qObj["answers"].toArray();
        QStringList answersList;
        for (const QJsonValue& ans : answersArray) {
            answersList.append(ans.toString());
        }
        qItem->setAnswers(answersList);

        // Правильный ответ
        QJsonValue correctVal = qObj["correctAnswer"];
        QString type = qItem->type();

        if (type == "single") {

            if (correctVal.isArray()) {
                QJsonArray arr = correctVal.toArray();

                if (!arr.isEmpty())
                    qItem->setCorrectAnswer(arr.first().toInt());
            }
            else {
                qItem->setCorrectAnswer(correctVal.toInt());
            }
        } else if (type == "multiple") {
            QList<int> correctList;
            if (correctVal.isArray()) {
                for (const QJsonValue& v : correctVal.toArray())
                    correctList.append(v.toInt());
            }
            qItem->setCorrectAnswer(QVariant::fromValue(correctList));
        }

        // Ответ пользователя (по умолчанию – значение из JSON или пустое)
        QJsonValue userVal = qObj["userAnswer"];
        if (type == "single") {
            qItem->setUserAnswer(userVal.toInt());
        } else if (type == "multiple") {
            QList<int> userList;
            if (userVal.isArray()) {
                for (const QJsonValue& v : userVal.toArray())
                    userList.append(v.toInt());
            }
            qItem->setUserAnswer(QVariant::fromValue(userList));
        }
        questions_.append(qItem);
    }
}
