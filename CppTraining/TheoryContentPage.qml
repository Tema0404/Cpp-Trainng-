//Страница конкретной теории

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtWebEngine
import QtWebView

Page{
    id: root

    property var stackView: null
    property string itemContent: "# Theory"
    property bool isComplete: false
    property string url_: "https://www.youtube.com/watch?v=13b5hHwRvVk"
    property var model: null
    property int index: 0
    property string backgroundColor:  "#415A77"


    background: Rectangle{
        color: "#0D1B2A"
    }

    ScrollView{
        id: scrollView

        anchors.fill: parent
        ScrollBar.vertical.policy: ScrollBar.AsNeeded
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
        ColumnLayout{
            spacing: 20
            width: scrollView.viewport ? scrollView.viewport.width : scrollView.width
            Label{
                id: mainText

                Layout.fillWidth: true
                Layout.margins: 20
                padding: 10

                text: itemContent
                wrapMode: Text.WordWrap
                textFormat: Label.MarkdownText

                font{
                    pixelSize: 20
                }

                background: Rectangle{
                    color: backgroundColor
                    radius: 5
                }
            }

            //Видео
            Rectangle{
                id: video

                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: root.width * 0.8
                Layout.preferredHeight: video.width * 0.6
                WebView {
                    url: url_
                    visible: !!url
                    anchors.fill: parent
                }
            }
            Component.onCompleted: {
                console.log("Received URL:", url_)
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
                    text: "Изучено"
                    font{
                        pixelSize: 20
                        bold: true
                    }
                    onClicked: {
                        isComplete = !isComplete
                        model.setComplete(index, isComplete)
                        stackView.pop()
                    }
                }
            }
        }
    }
}
