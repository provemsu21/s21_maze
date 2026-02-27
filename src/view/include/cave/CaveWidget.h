#ifndef VIEW_INCLUDE_CAVE_CAVEWIDGET_H_
#define VIEW_INCLUDE_CAVE_CAVEWIDGET_H_

#include "QtCore/qtmetamacros.h"
#include "QtGui/qwindowdefs.h"
#include "QtWidgets/qwidget.h"
#include <QWidget>

class Controller;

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

#endif // VIEW_INCLUDE_CAVE_CAVEWIDGET_H_
