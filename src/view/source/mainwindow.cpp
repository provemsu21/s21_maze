#include "../include/mainwindow.h"
#include "../../controller/controller.h"
#include "../include/cave/CaveWindow.h"
#include "../include/maze/MazeWindow.h"
#include "QtWidgets/qboxlayout.h"
#include "QtWidgets/qpushbutton.h"
#include "QtWidgets/qwidget.h"
#include <QLabel>

MainWindow::MainWindow(Controller *ctrl, QWidget *parent)
    : QMainWindow(parent), controller_(ctrl) {
  setWindowTitle(tr("A1_Maze_CPP"));
  resize(500, 400);
  setupUI();
}

void MainWindow::setupUI() {
  QWidget *central = new QWidget(this);
  setCentralWidget(central);

  central->setStyleSheet("background-color: #2b2b2b;");

  vbox_ = new QVBoxLayout(central);
  vbox_->setAlignment(Qt::AlignCenter);
  vbox_->setSpacing(16);
  vbox_->setContentsMargins(60, 40, 60, 40);

  QLabel *title = new QLabel(tr("A1 Maze"), central);
  title->setAlignment(Qt::AlignCenter);
  title->setStyleSheet("color: #ffffff;"
                       "font-size: 32px;"
                       "font-weight: bold;"
                       "letter-spacing: 4px;"
                       "margin-bottom: 20px;");
  vbox_->addWidget(title);

  QLabel *subtitle = new QLabel(tr("Maze & Cave Generator"), central);
  subtitle->setAlignment(Qt::AlignCenter);
  subtitle->setStyleSheet("color: #888888;"
                          "font-size: 13px;"
                          "margin-bottom: 10px;");
  vbox_->addWidget(subtitle);

  QString btnStyle = "QPushButton {"
                     "  background-color: #3c3f41;"
                     "  color: #ffffff;"
                     "  border: 1px solid #555555;"
                     "  border-radius: 8px;"
                     "  font-size: 15px;"
                     "  font-weight: bold;"
                     "  padding: 14px 0px;"
                     "}"
                     "QPushButton:hover {"
                     "  background-color: #4c5052;"
                     "  border: 1px solid #777777;"
                     "}"
                     "QPushButton:pressed {"
                     "  background-color: #2d5a8e;"
                     "  border: 1px solid #4a90d9;"
                     "}";

  QString exitStyle = "QPushButton {"
                      "  background-color: transparent;"
                      "  color: #888888;"
                      "  border: 1px solid #444444;"
                      "  border-radius: 8px;"
                      "  font-size: 13px;"
                      "  padding: 10px 0px;"
                      "}"
                      "QPushButton:hover {"
                      "  color: #cc4444;"
                      "  border: 1px solid #cc4444;"
                      "}";

  mazeBtn_ = new QPushButton(tr("  Maze"), central);
  mazeBtn_->setStyleSheet(btnStyle);
  mazeBtn_->setMinimumHeight(56);
  mazeBtn_->setCursor(Qt::PointingHandCursor);

  caveBtn_ = new QPushButton(tr("  Cave"), central);
  caveBtn_->setStyleSheet(btnStyle);
  caveBtn_->setMinimumHeight(56);
  caveBtn_->setCursor(Qt::PointingHandCursor);

  exitBtn_ = new QPushButton(tr("Exit"), central);
  exitBtn_->setStyleSheet(exitStyle);
  exitBtn_->setMinimumHeight(40);
  exitBtn_->setCursor(Qt::PointingHandCursor);

  vbox_->addWidget(mazeBtn_);
  vbox_->addWidget(caveBtn_);
  vbox_->addSpacing(8);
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
