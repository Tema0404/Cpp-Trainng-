import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Popup {
    id: root

    property string titleText: "Ошибка"
    property string messageText: "Произошла неизвестная ошибка"
    property string titleSymb: "⚠️"

    modal: true
    dim: true

    anchors.centerIn: Overlay.overlay

    width: 300
    height: 150
    padding: 20

    background: Rectangle {
        color: "#ffffff"
        radius: 12
        layer.enabled: true
    }

    enter: Transition {
        NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 200 }
        NumberAnimation { property: "scale"; from: 0.8; to: 1.0; duration: 200; easing.type: Easing.OutBack }
    }
    exit: Transition {
        NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 150 }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 16
        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            Label {
                text: titleSymb
                font.pixelSize: 28
                color: "#e74c3c"
            }

            Label {
                text: root.titleText
                font.pixelSize: 18
                font.bold: true
                color: "#2c3e50"
                Layout.fillWidth: true
                wrapMode: Text.Wrap
            }
        }

        Label {
            text: root.messageText
            font.pixelSize: 14
            color: "#34495e"
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
            Layout.preferredWidth: parent.width
        }

        Button {
            text: "OK"
            Layout.alignment: Qt.AlignRight
            Layout.preferredWidth: 100
            onClicked: root.close()
            background: Rectangle{
                color: "#415A77"
                radius: 5
                anchors.fill: parent
            }
        }
    }
}
