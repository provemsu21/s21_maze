#include "../../include/maze/MazeWidget.h"

#include <QPainter>
#include <QPen>

#include "../../../controller/controller.h"
#include "../../../model/include/maze.h"
#include "../../../model/include/point.h"

MazeWidget::MazeWidget(Controller *ctrl, QWidget *parent)
    : QWidget(parent), ctrl_(ctrl) {
  setFixedSize(ctrl_->getMazeWindowWidth(), ctrl_->getMazeWindowHeight());
}

void MazeWidget::paintEvent(QPaintEvent *event) {
  (void)event;
  QPainter painter(this);

  painter.fillRect(rect(), Qt::white);

  if (ctrl_->hasMaze()) {
    drawMaze(painter);
    drawSolution(painter);
  }
}

void MazeWidget::drawMaze(QPainter &painter) {
  const Maze *maze = ctrl_->getMaze();
  const auto &params = ctrl_->getMazeRenderParams();

  int cell_w = params.cellWidth;
  int cell_h = params.cellHeight;

  QPen pen(Qt::black, params.wallThickness);
  painter.setPen(pen);

  painter.drawRect(0, 0, params.windowWidth - 1, params.windowHeight - 1);

  int rows = static_cast<int>(maze->getRows());
  int cols = static_cast<int>(maze->getCols());

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      int x = j * cell_w;
      int y = i * cell_h;

      if (maze->hasRightWall(static_cast<size_t>(i), static_cast<size_t>(j))) {
        painter.drawLine(x + cell_w, y, x + cell_w, y + cell_h);
      }

      if (maze->hasBottomWall(static_cast<size_t>(i), static_cast<size_t>(j))) {
        painter.drawLine(x, y + cell_h, x + cell_w, y + cell_h);
      }
    }
  }
}

void MazeWidget::drawSolution(QPainter &painter) {
  const Path &solution = ctrl_->getSolutionPath();
  const auto &params = ctrl_->getMazeRenderParams();

  int cell_w = params.cellWidth;
  int cell_h = params.cellHeight;

  QPen pen(Qt::red, params.solutionLineWidth);

  painter.setPen(pen);

  for (size_t k = 0; k + 1 < solution.size(); ++k) {
    int x1 = solution[k].j * cell_w + cell_w / 2;
    int y1 = solution[k].i * cell_h + cell_h / 2;
    int x2 = solution[k + 1].j * cell_w + cell_w / 2;
    int y2 = solution[k + 1].i * cell_h + cell_h / 2;
    painter.drawLine(x1, y1, x2, y2);
  }
}

void MazeWidget::update() { QWidget::update(); }
