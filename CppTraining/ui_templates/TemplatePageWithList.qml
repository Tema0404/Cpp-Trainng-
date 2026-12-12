import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import com.TheoryModel
import "../"

Page{
    id: root

    property var stackView: null
    property var dataModel: null
    property string titlePage: "Теория"
    property string itemPagePath: ""
    property string textItemComplete: ""
    property string textItemNotComplete: ""
    property string backgroundColor: "#0D1B2A"
    property string itemColor: "#415A77"
    property string textColor: "white"
    property bool showNumComplete: false

    header: MainPagesHeader{
        id: headerMenu
        text: titlePage
    }
    background: Rectangle{
        id: backgroundRect
        color: backgroundColor
    }

    ListView{
        id: listView

        anchors{
            top: parent.top
            bottom: parent.bottom
            left: parent.left
            right: parent.right
            topMargin: 25
        }
        clip: true
        spacing: 25

        model: dataModel
        delegate: Rectangle{
            id: delegate

            required property string itemTitle
            required property int itemComplete
            required property string itemContent
            required property int index
            required property string itemUrl

            width: Math.min(Math.max(ListView.view.width * 0.65, 450), 891)
            height: 83
            radius: 26

            color: delegate.itemComplete ? Qt.darker(itemColor, 1.5)
                                         : itemColor

            RowLayout{
                id: textRow

                anchors{
                    top: parent.top
                    bottom: parent.bottom
                    left: parent.left
                    leftMargin: delegate.width * 0.036
                    right: parent.right
                }

                Text{
                    id: textTitle

                    Layout.fillWidth: true
                    Layout.maximumWidth: delegate.width * 0.63

                    elide: Text.ElideRight
                    fontSizeMode: Text.Fit
                    minimumPixelSize: 20
                    color: textColor
                    text: delegate.itemTitle
                    font{
                        pixelSize: 30
                        bold: true
                    }
                }
                Item{
                    Layout.fillWidth: true
                }

                Rectangle{
                    id: rectStatus

                    width: 164
                    height: 37
                    visible: delegate.width > 500
                    radius: 5
                    color: delegate.itemComplete ? "#0D8039" : backgroundColor
                    Layout.rightMargin: 19
                    Text{
                        id: textComplete

                        width: parent.width
                        height: parent.height
                        elide: Text.ElideRight
                        fontSizeMode: Text.Fit
                        minimumPixelSize: 20
                        color: textColor
                        text: delegate.itemComplete
                              ? (showNumComplete
                                    ? delegate.itemComplete + '%'
                                    : textItemComplete)
                              : textItemNotComplete

                        font{
                            pixelSize: 20
                            bold: true
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }
            }
            MouseArea{
                id: delegateMouseArea
                anchors.fill: parent

                onClicked: {
                    var params = {stackView: stackView,
                        itemContent: itemContent, isComplete: itemComplete,
                        model: dataModel, index: index};
                    if(itemUrl && itemUrl.trim() !== ""){
                        params.url_ = itemUrl;
                    }

                    stackView.push(itemPagePath, params)
                }
            }
        }
        Rectangle{
            id: rectStatistic

            width: 400
            height: 186
            color: itemColor
            radius: 26
            visible: parent.width > 1100
            anchors{
                left: parent.left
                leftMargin: Math.min(Math.max(parent.width * 0.65 + 40, 450 + 40), 891 + 40)
                top: parent.top
            }
            Text{
                id: titleStatistic
                text: "Прогресс"
                color: textColor
                anchors{
                    top: parent.top
                    topMargin: 23

                    horizontalCenter: parent.horizontalCenter
                }
                font{
                    pixelSize: 35
                    bold: true
                }
            }
            ProgressBar{
                id: progress

                value: 100 * dataModel.numComplete / dataModel.rowCount
                from: 0
                to: 100
                width: 247
                height: 10
                anchors{
                    top: titleStatistic.bottom
                    topMargin: 25
                    left: parent.left
                    leftMargin: 28
                }
                background: Rectangle{
                    radius: 5
                    color: backgroundColor
                }
                contentItem: Item{
                    implicitWidth: 247
                    implicitHeight: 10
                    Rectangle{
                        radius: 5
                        width: progress.visualPosition * parent.width
                        height: parent.height
                        color: "#2FDA2C"
                        transitions: Transition{
                            PropertyAnimation{
                                properties: "width"
                                duration: 300
                            }
                        }
                    }
                }
            }
            Text{
                id: progressPercent

                text: progress.value.toFixed(1) + "%"
                color: textColor
                font{
                    pixelSize: 20
                    bold: true
                }
                anchors{
                    left: progress.right
                    leftMargin: 20
                    verticalCenter: progress.verticalCenter
                }
            }
            Text{
                id: progressText

                text: dataModel.numComplete + '/' + dataModel.rowCount
                color: textColor
                anchors{
                    top: progress.bottom
                    topMargin: 47
                    horizontalCenter: parent.horizontalCenter
                }
                font{
                    pixelSize: 20
                    bold: true
                }
            }
        }
    }

}
