import QtQuick
import QtQuick.Controls

Button{
    id: root
    
    property string textTitle: "Текст"
    property string textStatistic: "0/0"

    property int fontSize: 20
    property string textColor: "white"
    property string btnColor: "#415A77"

    width: Math.min(Math.max(parent.width * 0.3, 150), 400)
    height: Math.min(Math.max(root.width * 0.4, 70), 160)

    Text{
        id: textMain

        text: textTitle
        color: textColor
        elide: Text.ElideRight
        anchors{
            top: parent.top
            left: parent.left
            right: parent.right
            topMargin: Math.min(Math.max(root.height * 0.22, 5), 35)
            leftMargin: Math.min(Math.max(root.width * 0.1, 5), 38)
            rightMargin: Math.min(Math.max(root.width * 0.1, 5), 20)
        }
        font{
            pixelSize: Math.min(Math.max(root.width * 0.22, 5), 35)
            bold: true
        }
    }

    Text{
        id: textStat

        text: textStatistic
        color: "#BFBFBF"
        clip: true
        anchors{
            top: parent.top
            bottom: parent.bottom
            right: parent.right
            left: parent.left
            topMargin: Math.min(Math.max(root.height * 0.72, textMain.anchors.topMargin + 10), 297)
            bottomMargin: 15
            rightMargin: 30
            leftMargin: Math.min(Math.max(root.width * 0.95, 5), 330)
        }
        font{
            pixelSize: 25
            bold: true
        }
    }

    ToolTip{
        id: customToolTip

        visible: hovered
        delay: 500
        timeout: 3000
        text: textTitle
        contentItem: Text{
            text: customToolTip.text
            color: textColor
            font.bold: true
        }
        background: Rectangle{
            color: "grey"
            radius: 8
        }
    }

    background: Rectangle{
        color: {
            if(parent.down) return Qt.darker(btnColor, 1.2)
            else if (parent.hovered) return Qt.darker(btnColor, 0.9)
            else return btnColor
        }
        radius: 26
    }

    font{
        pixelSize: fontSize
        bold: true
    }
}
