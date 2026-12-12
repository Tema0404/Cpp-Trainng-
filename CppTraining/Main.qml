import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    id: rootWindow

    width: 640
    height: 480
    minimumWidth: 400
    minimumHeight: 300

    visible: true
    title: qsTr("Cpp Training")
    color: "#0D1B2A"

    //Боковая панель
    SidePanel{
        id: rectangleMenu

        visible: {
                    var currentPage = stackView.currentItem.objectName;
                    return currentPage !== "entryPage"
                        && currentPage !== "registrationPage"
                        && currentPage !== "startPage";
                }
    }

    //stackView для страниц
    StackView{
        id: stackView
        anchors{
            top: parent.top
            topMargin: {
                if (stackView.currentItem.objectName === "entryPage"
                                    || stackView.currentItem.objectName === "registrationPage"
                                    || stackView.currentItem.objectName === "startPage")
                                    return 0;
                                else
                                    return 80;

            }
            bottom: parent.bottom
            bottomMargin: 38
            left:{
                if (stackView.currentItem.objectName === "entryPage"
                                    || stackView.currentItem.objectName === "registrationPage"
                                    || stackView.currentItem.objectName === "startPage")
                                    return parent.left;
                                else
                                    return rectangleMenu.right;
            }

            leftMargin: {
                if (stackView.currentItem.objectName === "entryPage"
                                    || stackView.currentItem.objectName === "registrationPage"
                                    || stackView.currentItem.objectName === "startPage")
                                    return 0;
                                else
                                    return rootWindow.width * 0.039;
            }

            right: parent.right

        }

        //Отключение анимаций
        pushEnter: Transition {}
        pushExit: Transition {}
        popEnter: Transition {}
        popExit: Transition {}
        replaceEnter: Transition {}
        replaceExit: Transition {}

        initialItem: StartPage{
            stackView: stackView
        }
    }

}
