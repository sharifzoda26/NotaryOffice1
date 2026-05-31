cmake_minimum_required(VERSION 3.16)
project(NotaryOffice VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

qt_standard_project_setup()

add_executable(NotaryOffice
    main.cpp
    mainwindow.cpp
    mainwindow.h
    dbmanager.cpp
    dbmanager.h
)

target_link_libraries(NotaryOffice Qt6::Core Qt6::Widgets Qt6::Sql)
