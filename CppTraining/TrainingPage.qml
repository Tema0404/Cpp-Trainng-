//Страница тренажера

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import com.TrainingModel 1.0
import "ui_templates"

Page {
    id: root

    property var stackView: null
    property string backgroundColor: "#415A77"
    property string backgroundPage: "#0D1B2A"

    // Данные вопроса
    property string questionText: ""
    property string questionType: ""
    property var answersList: []
    property var correctAnswer: []
    property var userAnswer: null
    property int questionId: -1
    property int interviewId: -1
    property bool answerChecked: false

    header: MainPagesHeader{
        id: headerMenu
        text: "Тренажер"
    }

    //Модель для отображения вариантов ответов
    ListModel { id: answersModel }

    background: Rectangle { color: backgroundPage }

    Connections {
        target: TrainingModel

        //Срабатывает когда загруже вопрос
        function onQuestionReady(text, fullData) {
            questionText = text
            questionType = fullData.type
            answersList = fullData.answers
            correctAnswer = fullData.correctAnswer
            questionId = fullData.questionId
            interviewId = fullData.interviewId
            userAnswer = null
            answerChecked = false

            //Заполнение модели ответов
            answersModel.clear()
            for (var i = 0; i < answersList.length; ++i) {
                answersModel.append({ "answerText": answersList[i] })
            }

            //Инициализация userAnswer в зависимости от типа вопроса
            if (questionType === "single") userAnswer = -1
            else if (questionType === "multiple") userAnswer = []
            else userAnswer = ""

            //Очистка результата, доступ к кнопке проверить
            resultLabel.text = ""
            buttonSend.enabled = true
        }

        //Обработка ошибки
        function onErrorOccurred(error) {
            resultLabel.text = "Ошибка: " + error
        }
    }

    // Левая панель – текст вопроса
    Rectangle {
        id: textTask

        color: backgroundColor
        width: parent.width * 0.35
        clip: true
        radius: 26
        anchors {
            left: parent.left
            top: parent.top
            topMargin: 20
            bottom: parent.bottom
            bottomMargin: 20
        }

        ScrollView {
            id: scrollView
            anchors.fill: parent
            anchors.margins: 10
            ScrollBar.vertical.policy: ScrollBar.AsNeeded
            ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

            contentItem: Flickable {
                id: flickable
                contentWidth: contentContainer.width
                contentHeight: contentContainer.height

                Item{
                    id: contentContainer
                    width: flickable.width
                    height: Math.max(flickable.height, questionLabel.implicitHeight)
                    Label {
                        id: questionLabel
                        anchors.centerIn: parent
                        width: parent.width - 20
                        wrapMode: Text.WordWrap
                        text: questionText || "Загрузка вопроса..."
                        font {
                            pixelSize: 30
                            bold: true
                        }
                        color: "white"
                        horizontalAlignment: Text.AlignHCenter
                    }
                }
            }
        }
    }

    // Правая панель – варианты ответов
    Rectangle {
        id: inputAnswer
        radius: 26
        color: backgroundColor
        clip: true
        width: parent.width * 0.55
        height: parent.height * 0.75
        anchors {
            left: textTask.right
            leftMargin: 30
            right: parent.right
            rightMargin: 20
            verticalCenter: parent.verticalCenter
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 10

            // Область для вариантов ответов
            ScrollView {
                id: scrollViewAnswers

                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumHeight: 100
                ScrollBar.vertical.policy: ScrollBar.AsNeeded
                ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

                ListView {
                    id: answersView

                    spacing: 20
                    anchors.fill: parent
                    model: answersModel
                    delegate: ItemDelegate {
                        width: scrollViewAnswers.width
                        height: Math.max(50, implicitHeight)
                        highlighted: false
                        background: Rectangle {
                            color: "transparent"
                        }

                        Loader {
                            anchors.fill: parent
                            sourceComponent: {
                                if (questionType === "single") return radioDelegate
                                else if (questionType === "multiple") return checkDelegate
                                else return null
                            }
                            onLoaded: {
                                if (item) {
                                    item.answerIndex = index
                                    item.answerText = model.answerText
                                }
                            }
                        }
                    }

                    // Делегат для одиночного выбора
                    Component {
                        id: radioDelegate
                        RadioButton {
                            property int answerIndex: -1
                            property string answerText: ""
                            text: answerText
                            checked: (userAnswer === answerIndex)
                            onToggled: {
                                if (checked) userAnswer = answerIndex
                            }
                            font.pixelSize: 20
                            spacing: 10
                            indicator.implicitWidth: 24
                            indicator.implicitHeight: 24

                            contentItem: Text {
                                text: parent.text
                                font: parent.font
                                wrapMode: Text.WordWrap
                                anchors.left: parent.left
                                anchors.leftMargin: (parent.indicator ? parent.indicator.width : 0) + parent.spacing + 10
                                anchors.right: parent.right
                                anchors.rightMargin: 10
                                anchors.verticalCenter: parent.verticalCenter
                                color: {
                                    if (!answerChecked) return "white"
                                    var isCorrect = (correctAnswer.indexOf(answerIndex) !== -1)
                                    var isUserSelected = (userAnswer === answerIndex)
                                    if (isCorrect) return "#4CAF50"
                                    else if (isUserSelected) return "#F44336"
                                    else return "white"
                                }
                            }
                        }
                    }

                    // Делегат для множественного выбора
                    Component {
                        id: checkDelegate
                        CheckBox {
                            property int answerIndex: -1
                            property string answerText: ""
                            text: answerText
                            checked: (userAnswer instanceof Array && userAnswer.indexOf(answerIndex) !== -1)
                            onToggled: {
                                if (checked) {
                                    if (!(userAnswer instanceof Array)) userAnswer = []
                                    if (userAnswer.indexOf(answerIndex) === -1)
                                        userAnswer.push(answerIndex)
                                } else {
                                    if (userAnswer instanceof Array) {
                                        var idx = userAnswer.indexOf(answerIndex)
                                        if (idx !== -1) userAnswer.splice(idx, 1)
                                    }
                                }
                            }
                            font.pixelSize: 20
                            spacing: 10
                            indicator.implicitWidth: 24
                            indicator.implicitHeight: 24

                            contentItem: Text {
                                text: parent.text
                                font: parent.font
                                wrapMode: Text.WordWrap
                                anchors.left: parent.left
                                anchors.leftMargin: (parent.indicator ? parent.indicator.width : 0) + parent.spacing + 10
                                anchors.right: parent.right
                                anchors.rightMargin: 10
                                anchors.verticalCenter: parent.verticalCenter
                                color: {
                                    if (!answerChecked) return "white"
                                    var isCorrect = (correctAnswer.indexOf(answerIndex) !== -1)
                                    var isUserSelected = (userAnswer instanceof Array && userAnswer.indexOf(answerIndex) !== -1)
                                    if (isCorrect) return "#4CAF50"
                                    else if (isUserSelected) return "#F44336"
                                    else return "white"
                                }
                            }
                        }
                    }
                }
            }

            // Блок результата
            Rectangle {
                Layout.fillWidth: true
                Layout.minimumHeight: 50
                Layout.preferredHeight: 60
                color: "#2C3E50"
                radius: 8
                visible: resultLabel.text !== ""

                Label {
                    id: resultLabel
                    anchors.centerIn: parent
                    font.pixelSize: 24
                    color: "white"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                }
            }
            // Строка с кнопками
            RowLayout {
                Layout.fillWidth: true
                spacing: 20

                Button {
                    id: buttonClose
                    Layout.fillWidth: true
                    Layout.minimumWidth: 100
                    Layout.preferredWidth: 150
                    background: Rectangle {
                        color: backgroundPage
                        radius: 8
                    }
                    text: "Закрыть"
                    font.pixelSize: 24
                    font.bold: true
                    onClicked: stackView.pop()
                }

                Button {
                    id: buttonNext
                    Layout.fillWidth: true
                    Layout.minimumWidth: 100
                    Layout.preferredWidth: 150
                    background: Rectangle {
                        color: backgroundPage
                        radius: 8
                    }
                    text: "Следующий"
                    font.pixelSize: 24
                    font.bold: true
                    onClicked: {
                        TrainingModel.fetchRandomQuestion()
                    }
                }

                Button {
                    id: buttonSend
                    Layout.fillWidth: true
                    Layout.minimumWidth: 100
                    Layout.preferredWidth: 150
                    background: Rectangle {
                        color: backgroundPage
                        radius: 8
                    }
                    text: "Проверить"
                    font.pixelSize: 24
                    font.bold: true
                    onClicked: checkAnswer()
                }
            }


        }
    }

    //Проверка отета пользователя
    function checkAnswer() {
        if (questionType === "") {
            resultLabel.text = "Вопрос не загружен"
            return
        }

        var isCorrect = false

        if (questionType === "single") {
            if (userAnswer === -1) {
                resultLabel.text = "Выберите вариант"
                return
            }
            isCorrect = (userAnswer === correctAnswer[0])
        } else if (questionType === "multiple") {
            if (!userAnswer || userAnswer.length === 0) {
                resultLabel.text = "Выберите хотя бы один вариант"
                return
            }
            var userSet = new Set(userAnswer)
            var correctSet = new Set(correctAnswer)
            if (userSet.size === correctSet.size) {
                var ok = true
                for (var val of userSet) {
                    if (!correctSet.has(val)) { ok = false; break }
                }
                isCorrect = ok
            } else {
                isCorrect = false
            }
        }

        // Формирование текста правильного ответа для отображения
        var correctText = ""
        if (questionType === "single") {
            var idx = correctAnswer[0]
            if (idx >= 0 && idx < answersList.length)
                correctText = answersList[idx]
            else
                correctText = "неизвестно"
        } else if (questionType === "multiple") {
            var texts = []
            for (var i = 0; i < correctAnswer.length; ++i) {
                var ind = correctAnswer[i]
                if (ind >= 0 && ind < answersList.length)
                    texts.push(answersList[ind])
                else
                    texts.push("?")
            }
            correctText = texts.join(", ")
        } else {
            correctText = correctAnswer[0].toString()
        }

        // Установка результата
        resultLabel.text = isCorrect ? "✅ Правильно!" : "❌ Неправильно"
        answerChecked = true
        buttonSend.enabled = false

        // Обновление ListView для применения цветов
        answersView.forceLayout()
    }

    Component.onCompleted: {
        TrainingModel.fetchRandomQuestion()
    }
}
