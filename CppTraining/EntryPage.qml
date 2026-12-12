//Окно входа

import QtQuick
import QtQuick.Controls
import com.UserModel
import "ui_templates"

Page{
    objectName: "entryPage"
    id: root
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
        text: "Вход"
        color: txtColor
        font{
            pixelSize: 40
            bold: true
        }

        anchors{
            horizontalCenter: parent.horizontalCenter
            bottom: parent.verticalCenter
            bottomMargin: 100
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

    //Кнопка входа
    Button{
        id: buttonEntry

        contentItem: Text{
            text: "Войти"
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
            top: inputPassword.bottom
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
            titleText: "Ошибка авторизации"
            messageText: "Неверный логин или пароль"
        }

        onClicked: {
            if(stackView){
                UserModel.userEntry(inputLogin.text, inputPassword.text)
            }
        }
        Connections{
            target: UserModel

            function onEntrySuccess(){
                stackView.push("MainPage.qml", {stackView: stackView})
            }
            function onEntryFailed(error){
                errorPopup.messageText = error
                errorPopup.open()
            }
        }
    }

    //Кнопка перехода к регистрации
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
            top: buttonEntry.bottom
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
                stackView.push("RegistrationPage.qml", {stackView: stackView})
        }
    }

}
