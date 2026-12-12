//Боковая панель

import QtQuick
import QtQuick.Controls
import com.UserModel
import "ui_templates"

Frame{
    id: rectangleMenu

    property string iconColor: "#0D1B2A"

    clip: true
    state: "closed"
    visible: stackView.currentItem
             && stackView.currentItem.objectName !== "entryPage"
    background: Rectangle{
        color: "#415A77"
        radius: 26
        border.color: "black"
        border.width: 1
    }
    anchors{
        left: parent.left
        top: parent.top
        bottom: parent.bottom
        leftMargin: 40
        topMargin: 39
        bottomMargin: 38
    }
    ScrollView{
        width: parent.width
        height: parent.height
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
        Column{
            width: parent.width
            height: parent.height
            spacing: 0
            Column{
                id: columnFirst

                topPadding:  parent.height * 0.04
                bottomPadding: 15
                spacing: parent.height * 0.037
                IconPanel{
                    id: iconCpp

                    textButton: "training"
                    widthImage: 48
                    heightImage: 48
                    enabled: false
                    textSize: 30
                    image: "../icons/cplus.png"
                }
                IconPanel{
                    id: iconOpen

                    textButton: "Скрыть панель"
                    widthImage: 50
                    heightImage: 50
                    onClicked: rectangleMenu.state === "open" ? rectangleMenu.state = "closed"
                                                              : rectangleMenu.state = "open"
                }
            }
            Rectangle{
                id: separatorFirst

                width: 350
                height: 5
                radius: 5
                color: "#1B263B"
            }

            Column{
                id: columnSecond

                spacing: parent.height * 0.037
                topPadding: 15
                bottomPadding: 15

                IconPanel{
                    id: iconHome

                    textButton: "Главная"
                    widthImage: 48
                    heightImage: 48
                    image: "../icons/home.png"
                    onClicked: stackView.replace("MainPage.qml", {stackView: stackView})
                }
                IconPanel{
                    id: iconBook

                    textButton: "Теория"
                    widthImage: 50
                    heightImage: 50
                    image: "../icons/theory.png"
                    onClicked: stackView.replace("TheoryListPage.qml", {stackView: stackView})
                }
                IconPanel{
                    id: iconTest

                    textButton: "Собеседования"
                    widthImage: 48
                    heightImage: 48
                    image: "../icons/interview.png"
                    onClicked: stackView.replace("InterviewListPage.qml", {stackView: stackView})
                }
                IconPanel{
                    id: iconTraining

                    textButton: "Тренажер"
                    widthImage: 50
                    heightImage: 50
                    image: "../icons/training.png"
                    onClicked: stackView.replace("TrainingPage.qml", {stackView: stackView})
                }
            }
            Rectangle{
                id: separatorSecond

                width: 350
                height: 5
                radius: 5
                color: "#1B263B"
            }

            Column{
                id: columnThree

                topPadding: 15
                spacing: rectangleMenu.height * 0.096

                IconPanel{
                    id: iconStatistic

                    textButton: "Статистика"

                    widthImage: 48
                    heightImage: 48
                    image: "../icons/statistic.png"
                    onClicked: stackView.replace("StatisticPage.qml", {stackView: stackView})
                }
                Row{
                    IconPanel{
                        id: iconUser

                        textButton: UserModel.login
                        widthImage: 50
                        heightImage: 50
                        enabled: false
                        color: "#415A77"
                        image: "../icons/icon_user.png"
                        width: 300
                    }
                    Button{
                        id: iconExit

                        height: 55
                        width: 55
                        background: Rectangle{
                            radius: 5
                            color: iconColor
                        }

                        Image{
                            source: "icons/exit.png"
                            anchors{
                                horizontalCenter: parent.horizontalCenter
                                verticalCenter: parent.verticalCenter
                            }
                        }
                        onClicked: {
                            rectangleMenu.state = "closed"
                            stackView.replace("EntryPage.qml", {stackView: stackView})
                        }
                    }
                }
            }
        }
    }

    transitions: Transition{
        PropertyAnimation{
            properties: "width"
            duration: 300
        }
    }

    states:[
        State{
            name: "closed"
            PropertyChanges {
                target: rectangleMenu;
                width:  75
            }
            PropertyChanges {
                target: iconOpen
                image: "../icons/show_panel.png"
            }
        },
        State{
            name: "open"
            PropertyChanges {
                target: rectangleMenu;
                width: 380
            }
            PropertyChanges {
                target: iconOpen
                image: "../icons/hide_panel.png"
            }
        }

    ]
}
