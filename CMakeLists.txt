cmake_minimum_required(VERSION 3.21)
project(QtSQLClinicSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.7.3 REQUIRED COMPONENTS Widgets Sql)

qt_add_executable(QtSQLClinicSystem
    main.cpp
    databasemanager.h databasemanager.cpp
    mainwindow.h mainwindow.cpp
    patientdialog.h patientdialog.cpp
    sexdelegate.h sexdelegate.cpp
)

target_link_libraries(QtSQLClinicSystem PRIVATE Qt6::Widgets Qt6::Sql)

if(WIN32)
    set_target_properties(QtSQLClinicSystem PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
