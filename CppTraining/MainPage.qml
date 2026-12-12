//Главная страница

import QtQuick
import QtQuick.Controls
import com.TheoryModel
import com.InterviewModel
import com.TrainingModel
import "ui_templates"

Page{
    id: root

    property var stackView: null
    property string backgroundColor: "#0D1B2A"
    property string btnColor: "#778DA9"

    header: MainPagesHeader{
        id: headerPage
    }

    background: Rectangle{
        id: backgroundRect
        color: backgroundColor
    }

    Component.onCompleted: {
        TheoryModel.loadTheoryList()
        InterviewModel.loadInterviewList()
    }
    onVisibleChanged: {
            if (visible) {
                // Перезагрзка данных при возврате на страницу
                TheoryModel.loadTheoryList()
                InterviewModel.loadInterviewList()
            }
    }

    //Грид с основными кнопками
    Grid{
        columns: 3

        columnSpacing: parent.width * 0.04
        rowSpacing: 20

        anchors{
            top: parent.top
            bottom: parent.bottom
            left: parent.left
            right: parent.right
            topMargin: 25
        }

        DefaultRectangleButton {
            id: btnTheory

            textTitle: "Теория"
            textStatistic: TheoryModel.numComplete + "/" + TheoryModel.rowCount
            onClicked: {
                if(stackView){
                    stackView.push("TheoryListPage.qml", {stackView: stackView})
                }
            }
        }

        DefaultRectangleButton {
            id: btnTest

            textTitle: "Собеседования"
            textStatistic: InterviewModel.numComplete + "/" + InterviewModel.rowCount
            onClicked: {
                if(stackView){
                    stackView.push("InterviewListPage.qml", {stackView: stackView})
                }
            }
        }

        DefaultRectangleButton {
            id: btnTraining

            textTitle: "Тренажер"
            textStatistic: ""
            onClicked: {
                if(stackView){
                    stackView.push("TrainingPage.qml", {stackView: stackView})
                }
            }
        }
    }
}
