#include "../../include/maze/MazeWindow.h"

#include "../../include/maze/MazeControlPanel.h"
#include "../../include/maze/MazeWidget.h"
#include "QtWidgets/qboxlayout.h"
#include "QtWidgets/qwidget.h"

MazeWindow::MazeWindow(Controller *ctrl, QWidget *parent)
    : QMainWindow(parent), controller_(ctrl) {
  setWindowTitle("Maze");
  setFixedSize(850, 550);

  QWidget *central = new QWidget(this);
  setCentralWidget(central);

  QHBoxLayout *hbox = new QHBoxLayout(central);

  maze_widget_ = new MazeWidget(controller_, central);
  maze_ctrl_panel_ = new MazeControlPanel(controller_, central);

  hbox->addWidget(maze_widget_);
  hbox->addWidget(maze_ctrl_panel_);

  connect(maze_ctrl_panel_, &MazeControlPanel::mazeUpdated, maze_widget_,
          &MazeWidget::update);
  connect(maze_ctrl_panel_, &MazeControlPanel::mazeSolved, maze_widget_,
          &MazeWidget::update);
}
