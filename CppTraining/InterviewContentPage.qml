//Страница конкретного собеседования

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtWebEngine
import QtWebView
import com.InterviewModel
import "ui_templates"

Page{
    id: root

    property var stackView: null
    property string itemContent: "Interview"
    property var dataObject: ({})
    property int isComplete: 0
    property string url_: "https://www.youtube.com/watch?v=13b5hHwRvVk"
    property var model: null
    property int index: 0
    property string backgroundColor:  "#415A77"
    property string textColor: "white"
    property var modelItemComplete: null

    Component.onCompleted: {
        if (itemContent) dataObject = JSON.parse(itemContent)
    }
    onItemContentChanged: {
        if (itemContent) dataObject = JSON.parse(itemContent)
    }

    //Результирующие всплывающие окна
    ErrorPopup{
        id: resultPopup
        titleText: "Результат теста"
    }
    ErrorPopup{
        id: errorPopup
        titleText: "Ошибка"
    }


    background: Rectangle{
        color: "#0D1B2A"
    }

    //Тест
    ScrollView{
        id: scrollView

        anchors.fill: parent
        ScrollBar.vertical.policy: ScrollBar.AsNeeded
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
        ColumnLayout{
            id: columnTest

            width: scrollView.availableWidth
            spacing: 25

            Text{
                text: dataObject.description
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                color: textColor
                font{
                    pixelSize: 30
                    bold: true
                }
            }
            ListView{
                Layout.fillWidth: true
                implicitHeight: contentHeight
                interactive: false
                clip: true

                model: dataObject.questions
                spacing: 20

                delegate: Item{
                    height: column.implicitHeight
                    width: parent ? parent.width : 0
                    property var question: modelData
                    property int questionIndex: index
                    Column{
                        id: column

                        width: parent.width * 0.5
                        spacing: 10
                        Text{
                            text: (index + 1) + ". " + question.text
                            color: textColor
                            Layout.fillWidth: true
                            wrapMode: Text.Wrap
                            font{
                                pixelSize: 20
                                bold: true
                            }
                        }
                        Loader{
                            width: parent.width
                            sourceComponent: {
                                if(question.type === "single") return singleComponent
                                else if (question.type === "multiple") return multipleComponent
                            }

                            //Компонент для вопроса с одним вариантом ответа
                            Component{
                                id: singleComponent
                                Column{
                                    Repeater{
                                        model: question.answers
                                        delegate: RadioButton{
                                            text: modelData
                                            checked: dataObject.questions[questionIndex].userAnswer === index
                                            onCheckedChanged: if (checked)
                                                                  dataObject.questions[questionIndex].userAnswer = index
                                        }
                                    }
                                }
                            }

                            //Компонент для вопроса с несколькими вариантами ответа
                            Component {
                                id: multipleComponent
                                Column{
                                    Repeater{
                                        model: question.answers
                                        delegate: CheckBox{
                                            text: modelData
                                            checked: (question.userAnswer.indexOf(index) !== -1)
                                            onCheckedChanged: {
                                                var arr = dataObject.questions[questionIndex].userAnswer
                                                        ? dataObject.questions[questionIndex].userAnswer.slice()
                                                        : []
                                                if(checked){
                                                    if(arr.indexOf(index) === -1) arr.push(index)
                                                } else{
                                                    var pos = arr.indexOf(index)
                                                    if(pos !== -1) arr.splice(pos, 1)
                                                }
                                                dataObject.questions[questionIndex].userAnswer = arr
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            //Кнопки
            Row{
                id: buttons

                property string buttonColor: "#778DA9"

                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                Button{
                    id: buttonClose

                    width: 200
                    height: 60
                    background: Rectangle{
                        color: buttons.buttonColor
                        radius: 5
                    }
                    text: "Закрыть"
                    font{
                        pixelSize: 20
                        bold: true
                    }
                    onClicked:{
                        stackView.pop()
                    }
                }
                Button{
                    id: buttonRead

                    width: 200
                    height: 60
                    background: Rectangle{
                        color: isComplete ? "#32CD32" : buttons.buttonColor
                        radius: 5
                    }
                    text: isComplete > 0
                          ? String(isComplete + '%')
                          : "Проверить"
                    font{
                        pixelSize: 20
                        bold: true
                    }

                    onClicked: {
                        var answers = []
                           for(var i = 0; i < dataObject.questions.length; i++){
                               var q = dataObject.questions[i]
                               var answer = q.userAnswer
                               answers.push({questionId: i, userAnswer: answer})
                           }
                           // Отправка ответа на сервер через модель
                        model.checkAnswers(index, answers)
                    }

                    //Обработка сигналов
                    Connections {
                        target: InterviewModel
                        function onResultReady(interviewIndex, correctCount, totalCount, percent) {
                                console.log("Interview", interviewIndex, "result:", correctCount, "/", totalCount, "=", percent + "%")
                                if(percent > root.isComplete){
                                    root.isComplete = percent
                                }

                                resultPopup.messageText = "Правильных ответов: " + correctCount + " из " + totalCount + "\nПроцент: " + percent + "%"
                                resultPopup.open()
                            }
                            function onErrorOccurred(errorMessage) {
                                console.error("Ошибка:", errorMessage)
                                errorPopup.messageText = errorMessage
                                errorPopup.open()
                            }
                    }
                }
            }
        }
    }
}

