cmake_minimum_required(VERSION 3.16)

project(A1_Maze VERSION 1.0
                DESCRIPTION "Maze & Cave"
                LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

add_library(model
    model/source/cave.cpp
    model/source/maze_generator.cpp
    model/source/maze_solver.cpp
    model/source/model.cpp
    model/source/parser.cpp
)
target_include_directories(model PUBLIC model/include)

add_library(controller controller/controller.cpp)
target_include_directories(controller PUBLIC controller)
target_link_libraries(controller PUBLIC model)

add_library(view
    view/source/mainwindow.cpp
    view/source/maze/MazeWidget.cpp
    view/source/maze/MazeControlPanel.cpp
    view/source/maze/MazeWindow.cpp
    view/source/cave/CaveWidget.cpp
    view/source/cave/CaveControlPanel.cpp
    view/source/cave/CaveWindow.cpp
    view/include/mainwindow.h
    view/include/maze/MazeWidget.h
    view/include/maze/MazeControlPanel.h
    view/include/maze/MazeWindow.h
    view/include/cave/CaveWidget.h
    view/include/cave/CaveControlPanel.h
    view/include/cave/CaveWindow.h
)
target_include_directories(view PUBLIC view/include)
set_target_properties(view PROPERTIES AUTOMOC ON)
target_link_libraries(view PUBLIC Qt6::Widgets controller)

qt_add_executable(main main.cpp)
target_link_libraries(main PRIVATE view)
