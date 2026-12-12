import QtQuick
import QtQuick.Controls

Button{
    id: root

    property alias textButton: textButton.text
    property alias textSize: textButton.font.pixelSize
    property alias image: iconImg.source
    property alias widthImage: iconImg.width
    property alias heightImage: iconImg.height
    property alias color: back.color
    property string backColor: "#415A77"

    clip: true
    height: 55
    width: 350
    background: Rectangle{
        color: if(parent.down && enabled) return Qt.darker(backColor, 1.2)
               else if (parent.hovered && enabled) return Qt.darker(backColor, 0.9)
               else return backColor
        radius: 5
    }

    Rectangle{
        id: back

        width: 55
        height: 55
        color: if(parent.down && enabled) return Qt.darker(iconColor , 1.2)
               else if (parent.hovered && enabled) return Qt.darker(iconColor , 0.6)
               else return iconColor
        radius: 5
        anchors{
            left: root.left
            verticalCenter: root.verticalCenter
        }

        Image{
            id: iconImg

            anchors{
                horizontalCenter: parent.horizontalCenter
                verticalCenter: parent.verticalCenter
            }
        }
    }
    Text{
        id: textButton

        text: "Hello"
        color: "white"
        anchors{
            left: back.right
            leftMargin: 10
            verticalCenter: root.verticalCenter
        }
        font{
            pixelSize: 20
            bold: true
        }
    }
}
