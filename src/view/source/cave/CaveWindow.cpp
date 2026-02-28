#include "../../include/cave/CaveWindow.h"

#include <QHBoxLayout>
#include <QWidget>

#include "../../include/cave/CaveControlPanel.h"
#include "../../include/cave/CaveWidget.h"

CaveWindow::CaveWindow(Controller *ctrl, QWidget *parent)
    : QMainWindow(parent), controller_(ctrl) {
  setWindowTitle("Cave");
  setFixedSize(850, 550);

  QWidget *central = new QWidget(this);
  setCentralWidget(central);

  QHBoxLayout *hbox = new QHBoxLayout(central);
  cave_widget_ = new CaveWidget(controller_, this);

  cave_ctrl_panel_ = new CaveControlPanel(controller_, this);

  hbox->addWidget(cave_widget_);

  hbox->addWidget(cave_ctrl_panel_);

  connect(cave_ctrl_panel_, &CaveControlPanel::caveUpdated, cave_widget_,
          &CaveWidget::update);
}
