#ifndef VIEW_INCLUDE_MAZE_MAZEWIDGET_H_
#define VIEW_INCLUDE_MAZE_MAZEWIDGET_H_

#include <QWidget>

#include "QtCore/qtmetamacros.h"
#include "QtGui/qwindowdefs.h"
#include "QtWidgets/qwidget.h"

class Controller;

/// @brief Виджет отрисовки лабиринта и пути решения.
/// @details Перерисовывается через сигнал mazeUpdated / mazeSolved
///          из MazeControlPanel.
class MazeWidget : public QWidget {
  Q_OBJECT
 public:
  explicit MazeWidget(Controller *ctrl, QWidget *parent = nullptr);

 public slots:
  void update();

 protected:
  void paintEvent(QPaintEvent *event) override;

 private:
  void drawMaze(QPainter &painter);
  void drawSolution(QPainter &painter);
  Controller *ctrl_;
};

#endif  // VIEW_INCLUDE_MAZE_MAZEWIDGET_H_
