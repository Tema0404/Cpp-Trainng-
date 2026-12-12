cmake_minimum_required(VERSION 3.16)

project(Cpp_Training VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS HttpServer)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appCpp_Training
    cpp/main.cpp
)

qt_add_qml_module(appCpp_Training
    URI Cpp_Training
    QML_FILES
        StartPage.qml
        Main.qml
        EntryPage.qml
        MainPage.qml
        TheoryListPage.qml
        TheoryContentPage.qml
        SidePanel.qml
        InterviewListPage.qml
        InterviewContentPage.qml


        RegistrationPage.qml
        StatisticPage.qml
        TrainingPage.qml

        ui_templates/IconPanel.qml
        ui_templates/TemplatePageWithList.qml
        ui_templates/DefaultRectangleButton.qml
        ui_templates/ErrorPopup.qml
        ui_templates/MainPagesHeader.qml
    RESOURCES
        icons/cplus.png
        icons/hide_panel.png
        icons/show_panel.png
        icons/home.png
        icons/theory.png
        icons/training.png
        icons/statistic.png
        icons/interview.png
        icons/icon_user.png
        icons/exit.png
        icons/cplus.svg
    SOURCES
        DataModel.h cpp/DataModel.cpp
        ModelItem.h cpp/ModelItem.cpp
        ApiGateway.h cpp/ApiGateway.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appCpp_Training PROPERTIES
    #    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appCpp_Training
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appCpp_Training
    PRIVATE Qt6::Quick
)
target_link_libraries(appCpp_Training PRIVATE Qt6::Widgets)
target_link_libraries(appCpp_Training PRIVATE Qt6::HttpServer)

include(GNUInstallDirs)
install(TARGETS appCpp_Training
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
