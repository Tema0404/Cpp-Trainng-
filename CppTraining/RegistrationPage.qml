//Окно регистрации

import QtQuick
import QtQuick.Controls
import com.UserModel
import "ui_templates"

Page{
    id: root

    objectName: "registrationPage"
    property string backgroundColor: "#0D1B2A"
    property string txtColor: "#E0E1DD"
    property string fieldColor: "#778DA9"
    property var stackView: null
    signal buttonClicked();

    background: Rectangle{
        id: backgroundRect
        color: backgroundColor
    }

    Text{
        id: txtEntry
        text: "Регистрация"
        color: txtColor
        font{
            pixelSize: 40
            bold: true
        }

        anchors{
            horizontalCenter: parent.horizontalCenter
            bottom: parent.verticalCenter
            bottomMargin: 130
        }
    }

    Text{
        id: txtLogin

        text: "Логин"
        color: txtColor
        font{
            pixelSize: 20
            bold: true
        }
        anchors{
            top: txtEntry.bottom
            topMargin: 20
            horizontalCenter: parent.horizontalCenter
        }
    }

    //Ввод логина
    TextField{
        id: inputLogin

        width: 200
        height: 45
        color: txtColor
        font.bold: true
        anchors{
            top: txtLogin.bottom
            horizontalCenter: parent.horizontalCenter
            topMargin: 10
        }
        background: Rectangle{
            color: fieldColor
            radius: 5
        }
    }

    Text{
        id: txtPassword
        text: "Пароль"
        color: txtColor
        font{
            pixelSize: 20
            bold: true
        }
        anchors{
            top: inputLogin.bottom
            topMargin: 20
            horizontalCenter: parent.horizontalCenter
        }
    }

    //Ввод пароля
    TextField{
        id: inputPassword
        width: 200
        height: 45
        color: txtColor
        font.bold: true
        anchors{
            top: txtPassword.bottom
            horizontalCenter: parent.horizontalCenter
            topMargin: 10
        }
        background: Rectangle{
            color: fieldColor
            radius: 5
        }
    }

    Text{
        id: txtPasswordReplay
        text: "Повторите пароль"
        color: txtColor
        font{
            pixelSize: 20
            bold: true
        }
        anchors{
            top: inputPassword.bottom
            topMargin: 20
            horizontalCenter: parent.horizontalCenter
        }
    }

    //Повторный ввод пароля
    TextField{
        id: inputPasswordReplay
        width: 200
        height: 45
        color: txtColor
        font.bold: true
        anchors{
            top: txtPasswordReplay.bottom
            horizontalCenter: parent.horizontalCenter
            topMargin: 10
        }
        background: Rectangle{
            color: fieldColor
            radius: 5
        }
    }

    //Кнопка регистрации
    Button{
        id: buttonRegistration

        contentItem: Text{
            text: "Регистрация"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
            font{
                pixelSize: 18
                bold: true
            }
            color: txtColor
        }
        width: inputLogin.width / 1.25
        height: inputLogin.height * 0.9
        anchors{
            top: inputPasswordReplay.bottom
            horizontalCenter: parent.horizontalCenter
            topMargin: 30
        }
        background: Rectangle{
            color: "#415A77"
            radius: 5
            anchors.fill: parent
        }
        ErrorPopup{
            id: errorPopup
            titleText: "Ошибка регистрации"
        }

        onClicked: {
            if(inputPassword.text !== inputPasswordReplay.text){
                errorPopup.messageText = "Пароли не совпадают"
                errorPopup.open()
            }
            else if(stackView){
                UserModel.userRegistration(inputLogin.text, inputPassword.text)
            }
        }
        Connections{
            target: UserModel

            function onRegistrationSuccess(){
                stackView.push("MainPage.qml", {stackView: stackView})
            }
            function onRegistrationFailed(error){
                errorPopup.messageText = error
                errorPopup.open()
            }
        }
    }

    //Кнопка перехода ко входу
    Button{
        id: buttonEntry

        contentItem: Text{
            text: "Вход"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
            font{
                pixelSize: 20
                bold: true
            }
            color: txtColor
        }
        width: inputLogin.width / 1.25
        height: inputLogin.height * 0.9
        anchors{
            top: buttonRegistration.bottom
            horizontalCenter: parent.horizontalCenter
            topMargin: 20
        }
        background: Rectangle{
            color: "#415A77"
            radius: 5
            anchors.fill: parent
        }

        onClicked: {
            if(stackView)
                stackView.push("EntryPage.qml", {stackView: stackView})
        }
    }

}
