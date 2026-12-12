#ifndef MODELITEM_H
#define MODELITEM_H

#include <QObject>
#include <QSet>
#include <QUrl>
#include <QVariant>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

//Базовый класс модели
class ModelItem : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY titleChanged)
    Q_PROPERTY(int isComplete READ isComplete WRITE setIsComplete NOTIFY isCompleteChanged)
    Q_PROPERTY(QString content READ content WRITE setContent NOTIFY contentChanged)
public:
    explicit ModelItem(const int id, QObject *parent = nullptr);
    ModelItem(const int id, QString title, int isCompleted, QString theory);

    QString title() const;
    void setTitle(const QString& newTitle);

    int isComplete() const;
    void setIsComplete(const int& newComplete);

    QString content() const;
    void setContent(const QString& newContent);

    int id() const;
signals:
    void titleChanged();
    void isCompleteChanged();
    void contentChanged();
private:
    int id_ = 0;
    QString title_ = "";
    int isComplete_ = 0;
    QString content_ = "";
};

//Компонент теории
class TheoryItem : public ModelItem
{
    Q_OBJECT
    Q_PROPERTY(QString url READ url WRITE setUrl NOTIFY urlChanged)
public:
    explicit TheoryItem(const int id, QObject *parent = nullptr);
    TheoryItem(const int id, QString title, int isCompleted, QString theory, QString url = QString());

    QString url() const;
    void setUrl(const QString& newUrl);
signals:
    void urlChanged();
private:
    QString url_;
};

//Класс конкретного вопроса
class QuestionItem : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int id READ id CONSTANT)
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(QString type READ type WRITE setType NOTIFY typeChanged)
    Q_PROPERTY(QStringList answers READ answers WRITE setAnswers NOTIFY answersChanged)
    Q_PROPERTY(QVariant correctAnswer READ correctAnswer WRITE setCorrectAnswer NOTIFY correctAnswerChanged)
    Q_PROPERTY(QVariant userAnswer READ userAnswer WRITE setUserAnswer NOTIFY userAnswerChanged)
public:
    explicit QuestionItem(QObject *parent = nullptr);

    int id() const;;
    void setId(const int id);

    QString text() const;
    void setText(const QString &text);

    QString type() const;
    void setType(const QString &type);

    QStringList answers() const;
    void setAnswers(const QStringList &answers);

    QVariant correctAnswer() const;
    void setCorrectAnswer(const QVariant &correctAnswer);

    QVariant userAnswer() const;
    void setUserAnswer(const QVariant &userAnswer);
signals:
    void textChanged();
    void typeChanged();
    void answersChanged();
    void correctAnswerChanged();
    void userAnswerChanged();
private:
    int id_ = 0;
    QString text_;
    QString type_;
    QStringList answers_;
    QVariant correctAnswer_;
    QVariant userAnswer_;
};

//Компонент собеседования
class InterviewItem : public ModelItem
{
    Q_OBJECT
    Q_PROPERTY(QString url READ url WRITE setUrl NOTIFY urlChanged)
public:
    explicit InterviewItem(const int id, QObject *parent = nullptr);
    InterviewItem(const int id, QString title, int isCompleted, QString question, QString url = QString());

    QString url() const;
    void setUrl(const QString& newUrl);

    QVector<QuestionItem*> questions();
signals:
    void urlChanged();
private:
    void parseJsonQuestions(const QString& jsonString);
    QVector<QuestionItem*> questions_;
    QString url_;
};

#endif // MODELITEM_H
