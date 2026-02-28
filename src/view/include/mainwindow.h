#ifndef VIEW_INCLUDE_MAINWINDOW_H_
#define VIEW_INCLUDE_MAINWINDOW_H_

#include "QtCore/qtmetamacros.h"
#include "QtWidgets/qboxlayout.h"
#include "QtWidgets/qpushbutton.h"
#include "QtWidgets/qwidget.h"
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <memory>

class Controller;
class MazeWindow;
class CaveWindow;

/// @brief Главное окно приложения — точка входа в UI.
/// @details Содержит три кнопки: открыть окно лабиринта,
///          открыть окно пещеры, выйти из приложения.
///          Дочерние окна создаются лениво при первом открытии.
class MainWindow : public QMainWindow {
  Q_OBJECT;

private:
  Controller *controller_;

  QPushButton *mazeBtn_;
  QPushButton *caveBtn_;
  QPushButton *exitBtn_;

  QVBoxLayout *vbox_;

  MazeWindow *mazeWindow_ = nullptr;
  CaveWindow *caveWidget_ = nullptr;

  void setupUI();

private slots:
  void onMazeBtnClicked();
  void onCaveBtnClicked();
  void onExitBtnClicked();

public:
  explicit MainWindow(Controller *ctrl, QWidget *parent = nullptr);
};

#endif // VIEW_INCLUDE_MAINWINDOW_H_
