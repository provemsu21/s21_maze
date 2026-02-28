#ifndef VIEW_CAVE_CAVEWINDOW_H_
#define VIEW_CAVE_CAVEWINDOW_H_

#include <QMainWindow>

class Controller;
class CaveControlPanel;
class CaveWidget;

/// @brief Окно пещеры: объединяет виджет отрисовки и панель управления.
class CaveWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit CaveWindow(Controller *controller, QWidget *parent = nullptr);

 private:
  Controller *controller_;
  CaveWidget *cave_widget_;
  CaveControlPanel *cave_ctrl_panel_;
};

#endif  // VIEW_CAVE_CAVEWINDOW_H_
