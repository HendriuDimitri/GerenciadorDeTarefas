cmake_minimum_required(VERSION 3.5)

project(GerenciadorDeTarefasQt)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_AUTOMOC ON)
set(CMAKE_PREFIX_PATH "C:/Qt/6.5.0/msvc2019_64")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_executable(${PROJECT_NAME}
    main.cpp
    mainwindow.cpp
    mainwindow.h
    processmanager.cpp
    processmanager.h
)

target_link_libraries(${PROJECT_NAME} Qt6::Core Qt6::Widgets)
