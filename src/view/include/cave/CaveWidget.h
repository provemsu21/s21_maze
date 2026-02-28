#ifndef VIEW_INCLUDE_CAVE_CAVEWIDGET_H_
#define VIEW_INCLUDE_CAVE_CAVEWIDGET_H_

#include <QWidget>

#include "QtCore/qtmetamacros.h"
#include "QtGui/qwindowdefs.h"
#include "QtWidgets/qwidget.h"

class Controller;

/// @brief Виджет отрисовки пещеры.
/// @details Живые ячейки (1) — чёрные, мёртвые (0) — белые.
///          Фон по умолчанию чёрный.
class CaveWidget : public QWidget {
  Q_OBJECT
 public:
  explicit CaveWidget(Controller *ctrl, QWidget *parent = nullptr);

 public slots:
  void update();

 protected:
  void paintEvent(QPaintEvent *event) override;

 private:
  void drawCave(QPainter &painter);
  Controller *ctrl_;
};

#endif  // VIEW_INCLUDE_CAVE_CAVEWIDGET_H_
