//Стартовое окно

import QtQuick
import QtQuick.Controls
import QtQuick.VectorImage

Page{
    id: root

    objectName: "startPage"
    property string textColor: "white"
    property string backgroundColor: "#0D1B2A"
    property var stackView: null

    background: Rectangle{
        color: backgroundColor
    }
    Row {
        id: titleContainer

        anchors.centerIn: parent
        spacing: 0

        Rectangle {
            id: logo

            width: height
            height: Math.min(root.height * 0.4, 185)

            color: backgroundColor

            VectorImage {
                anchors.fill: parent
                source: "icons/cplus.svg"
            }
        }

        Rectangle {
            id: rectangleText

            width: 0
            height: logo.height
            color: backgroundColor
            clip: true

            Text {
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                text: "training"
                color: textColor
                font {
                    pixelSize: 117
                    bold: true
                }
            }

            //Настройка анимации
            NumberAnimation on width {
                from: 0
                to: 450
                duration: 1500
                easing.type: Easing.OutCubic
                running: true //Запуск при открытии страницы
            }
        }
    }

    //Кнопка перехода ко входу
    Button{
        id: duttonEntry

        width: 343
        height: 77
        anchors{
            top: titleContainer.bottom
            topMargin: parent.height * 0.088
            horizontalCenter: parent.horizontalCenter
        }

        background: Rectangle{
            color: "#778DA9"
            radius: 5
        }
        onClicked:{
            stackView.replace("EntryPage.qml", {stackView: stackView})
        }
        Text{
            anchors{
                horizontalCenter: parent.horizontalCenter
                verticalCenter: parent.verticalCenter
            }

            text: "Начать"
            color: textColor
            font{
                pixelSize: 62
                bold: true
            }
        }
    }
}
