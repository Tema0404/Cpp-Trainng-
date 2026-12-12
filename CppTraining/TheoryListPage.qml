//Список теории

import com.TheoryModel
import "ui_templates"

TemplatePageWithList{
    id: root

    dataModel: TheoryModel
    titlePage: "Теория"
    itemPagePath: "../TheoryContentPage.qml"
    textItemComplete: "Прочитано"
    textItemNotComplete: "Не прочитано"
}
