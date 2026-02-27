#include "../include/mainwindow.h"
#include "../../controller/controller.h"
#include "../include/cave/CaveWindow.h"
#include "../include/maze/MazeWindow.h"
#include "QtWidgets/qboxlayout.h"
#include "QtWidgets/qpushbutton.h"
#include "QtWidgets/qwidget.h"

MainWindow::MainWindow(Controller *ctrl, QWidget *parent)
    : QMainWindow(parent), controller_(ctrl) {
  setWindowTitle(tr("A1_Maze_CPP"));
  resize(850, 550);
  setupUI();
}

void MainWindow::setupUI() {
  QWidget *central = new QWidget(this);
  setCentralWidget(central);

  mazeBtn_ = new QPushButton(tr("Maze"), central);
  caveBtn_ = new QPushButton(tr("Cave"), central);
  exitBtn_ = new QPushButton(tr("Exit"), central);

  vbox_ = new QVBoxLayout(central);

  vbox_->addWidget(mazeBtn_);
  vbox_->addWidget(caveBtn_);
  vbox_->addWidget(exitBtn_);

  connect(mazeBtn_, &QPushButton::clicked, this, &MainWindow::onMazeBtnClicked);
  connect(caveBtn_, &QPushButton::clicked, this, &MainWindow::onCaveBtnClicked);
  connect(exitBtn_, &QPushButton::clicked, this, &MainWindow::onExitBtnClicked);
}

void MainWindow::onMazeBtnClicked() {
  if (!mazeWindow_) {
    mazeWindow_ = new MazeWindow(controller_);
  }
  mazeWindow_->show();
  mazeWindow_->raise();
  mazeWindow_->activateWindow();
}

void MainWindow::onCaveBtnClicked() {
  if (!caveWidget_) {
    caveWidget_ = new CaveWindow(controller_, this);
  }
  caveWidget_->show();
  caveWidget_->raise();
  caveWidget_->activateWindow();
}

void MainWindow::onExitBtnClicked() { close(); }
