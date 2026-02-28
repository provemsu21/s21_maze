#include "../../include/cave/CaveWidget.h"

#include <QBrush>
#include <QPainter>
#include <QPen>

#include "../../../controller/controller.h"
#include "../../../model/include/cave.h"

CaveWidget::CaveWidget(Controller *ctrl, QWidget *parent)
    : QWidget(parent), ctrl_(ctrl) {
  setFixedSize(ctrl_->getCaveWindowWidth(), ctrl_->getCaveWindowHeight());
}

void CaveWidget::paintEvent(QPaintEvent *event) {
  (void)event;

  QPainter painter(this);

  painter.fillRect(rect(), Qt::black);

  if (ctrl_->hasCave()) {
    drawCave(painter);
  }
}

void CaveWidget::drawCave(QPainter &painter) {
  const Cave *cave = ctrl_->getCave();
  const auto &params = ctrl_->getCaveRenderParams();
  int cell_w = params.cellWidth;
  int cell_h = params.cellHeight;
  int rows = static_cast<int>(cave->getRows());

  int cols = static_cast<int>(cave->getCols());
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      int x = j * cell_w;
      int y = i * cell_h;
      int cell_val =
          cave->getCave().at(static_cast<size_t>(i), static_cast<size_t>(j));
      if (cell_val == 0) {
        painter.fillRect(x, y, cell_w, cell_h, Qt::white);
      }
    }
  }
}

void CaveWidget::update() { QWidget::update(); }
