cmake_minimum_required(VERSION 3.16)

project(ServiceTests LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS HttpServer)

add_executable(ServiceTests
  main.cpp
  DataBasecontroller.h DataBasecontroller.cpp
  StructuresData.h
  Server.h Server.cpp
  TestsService.h TestsService.cpp
)
target_link_libraries(ServiceTests PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(ServiceTests PRIVATE Qt${QT_VERSION_MAJOR}::Sql)
target_link_libraries(ServiceTests PRIVATE Qt${QT_VERSION_MAJOR}::HttpServer)

include(GNUInstallDirs)
install(TARGETS ServiceTests
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
