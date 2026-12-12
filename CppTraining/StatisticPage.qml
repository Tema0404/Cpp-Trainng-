import QtQuick
import QtQuick.Controls
import com.StatisticModel
import "ui_templates"

Page{
    id: root

    property var stackView: null
    property string backgroundColor: "#0D1B2A"
    property string itemColor: "#415A77"
    property string textColor: "white"

    header: MainPagesHeader{
        id: headerPage
        text: "Статистика"
    }

    background: Rectangle{
        id: backgroundRect
        color: backgroundColor
    }

    //Грид с блоками статистики
    Grid{
        columns: 2
        columnSpacing: parent.width * 0.04
        rowSpacing: parent.width * 0.04

        anchors{
            top: parent.top
            bottom: parent.bottom
            left: parent.left
            right: parent.right
            topMargin: 25
        }

        //Статистика собеседований
        Rectangle{
            id: interviewStat
            color: itemColor
            clip: true
            radius: 26
            width: Math.min(Math.max(parent.width * 0.4, 150), 525)
            height: Math.min(Math.max(interviewStat.width * 0.45, 70), 230)
            Text{
                id: interviewTitle
                text: "Собеседования"
                color: textColor
                elide: Text.ElideRight
                horizontalAlignment: Text.AlignHCenter
                clip: true
                font{
                    pixelSize: Math.min(Math.max(root.width * 0.22, 10), 35)
                    bold: true
                }
                anchors{
                    top: parent.top
                    topMargin: Math.min(Math.max(root.height * 0.087, 0), 20)
                    left: parent.left
                    right: parent.right
                }
            }
            ScrollView{
                anchors{
                    top: interviewTitle.bottom
                    topMargin: 10
                    left: parent.left
                    leftMargin: parent.width * 0.08
                    right: parent.right
                    bottom: parent.bottom
                }
                ScrollBar.vertical.policy: ScrollBar.AsNeeded
                ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
                Column{
                    spacing: 5

                    Row{

                        Text{
                            text: "Пройдено: "
                            color: textColor
                            font{
                                pixelSize: 20
                                bold: true
                            }
                        }
                        Text{
                            text: StatisticModel.interviewComplete()
                            color: Qt.darker(textColor, 1.4)
                            font{
                                pixelSize: 20
                                bold: true
                            }
                        }
                    }

                    Column{
                        Text{
                            text: "Лучший результат: "
                            color: textColor
                            font{
                                pixelSize: 20
                                bold: true
                            }
                        }
                        Text{
                            text: StatisticModel.interviewBest()
                            width: interviewStat.width * 0.7
                            wrapMode: Text.WordWrap
                            color: Qt.darker(textColor, 1.4)
                            font{
                                pixelSize: 20
                                bold: true
                            }
                        }
                    }
                    Column{
                        Text{
                            text: "Худший результат: "
                            color: textColor
                            font{
                                pixelSize: 20
                                bold: true
                            }
                        }
                        Text{
                            text: StatisticModel.interviewBad()
                            color: Qt.darker(textColor, 1.4)
                            width: interviewStat.width * 0.7
                            wrapMode: Text.WordWrap
                            font{
                                pixelSize: 20
                                bold: true
                            }
                        }
                    }
                }
            }
        }

        //Статистика пользователя
        Rectangle{
            id: userStat
            color: itemColor
            radius: 26
            clip: true
            width: Math.min(Math.max(parent.width * 0.4, 150), 525)
            height: Math.min(Math.max(userStat.width * 0.45, 70), 230)
            Text{
                id: userTitle
                text: "Аккаунт"
                color: textColor
                elide: Text.ElideRight
                horizontalAlignment: Text.AlignHCenter
                clip: true
                font{
                    pixelSize: Math.min(Math.max(root.width * 0.22, 10), 35)
                    bold: true
                }
                anchors{
                    top: parent.top
                    topMargin: Math.min(Math.max(root.height * 0.087, 0), 20)
                    left: parent.left
                    right: parent.right
                }
            }
            Column{
                spacing: 10
                anchors{
                    top: userTitle.bottom
                    topMargin: 10
                    left: parent.left
                    leftMargin: parent.width * 0.08
                }

                Row{
                    Text{
                        text: "Логин: "
                        color: textColor
                        font{
                            pixelSize: 20
                            bold: true
                        }
                    }
                    Text{
                        text: StatisticModel.accountLogin()
                        color: Qt.darker(textColor, 1.4)
                        font{
                            pixelSize: 20
                            bold: true
                        }
                    }
                }

                Row{
                    Text{
                        text: "Дата регистрации: "
                        color: textColor
                        font{
                            pixelSize: 20
                            bold: true
                        }
                    }
                    Text{
                        text: StatisticModel.accountDate()
                        color: Qt.darker(textColor, 1.4)
                        font{
                            pixelSize: 20
                            bold: true
                        }
                    }
                }
            }
        }
    }
}
