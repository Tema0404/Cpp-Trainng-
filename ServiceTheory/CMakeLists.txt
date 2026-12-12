cmake_minimum_required(VERSION 3.16)

project(ServiceTheory LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS HttpServer)

add_executable(ServiceTheory
  main.cpp
  DataBaseController.h DataBaseController.cpp
  StructuresData.h
  Server.h Server.cpp
  TheoryService.h TheoryService.cpp


)
target_link_libraries(ServiceTheory PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(ServiceTheory PRIVATE Qt${QT_VERSION_MAJOR}::Sql)
target_link_libraries(ServiceTheory PRIVATE Qt${QT_VERSION_MAJOR}::Network)
target_link_libraries(ServiceTheory PRIVATE Qt${QT_VERSION_MAJOR}::HttpServer)

include(GNUInstallDirs)
install(TARGETS ServiceTheory
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
