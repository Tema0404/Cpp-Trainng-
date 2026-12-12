//Список собеседований

import QtQuick
import com.InterviewModel
import "ui_templates"

TemplatePageWithList{
    id: root

    dataModel: InterviewModel
    titlePage: "Собеседования"
    itemPagePath: "../InterviewContentPage.qml"
    textItemComplete: "Пройдено"
    textItemNotComplete: "Не пройдено"
    showNumComplete: true
}
