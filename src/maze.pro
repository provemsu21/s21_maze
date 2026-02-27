TEMPLATE = app
TARGET = Maze
QT = core gui widgets
HEADERS += model/include/cave.h \
           model/include/cave_services.h \
           model/include/matrix.h \
           model/include/maze.h \
           model/include/maze_generator.h \
           model/include/maze_services.h \
           model/include/maze_solver.h \
           model/include/model.h \
           model/include/parser.h \
           model/include/point.h \
           controller/controller.h \
           view/include/mainwindow.h \
           view/include/cave/CaveWindow.h \
           view/include/cave/CaveControlPanel.h \
           view/include/cave/CaveWidget.h \
           view/include/maze/MazeWidget.h \
           view/include/maze/MazeControlPanel.h \
           view/include/maze/MazeWindow.h
SOURCES += main.cpp \
           model/source/cave.cpp \
           model/source/maze_generator.cpp \
           model/source/maze_solver.cpp \
           model/source/model.cpp \
           model/source/parser.cpp \
           controller/controller.cpp \
           view/source/mainwindow.cpp \
           view/source/cave/CaveWindow.cpp \
           view/source/cave/CaveControlPanel.cpp \
           view/source/cave/CaveWidget.cpp \
           view/source/maze/MazeWidget.cpp \
           view/source/maze/MazeControlPanel.cpp \
           view/source/maze/MazeWindow.cpp
