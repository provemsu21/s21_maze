#ifndef VIEW_MAZE_MAZEWINDOW_H_
#define VIEW_MAZE_MAZEWINDOW_H_

#include <QMainWindow>

class Controller;
class MazeControlPanel;
class MazeWidget;

/// @brief Окно лабиринта: объединяет виджет отрисовки и панель управления.
class MazeWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit MazeWindow(Controller *controller, QWidget *parent = nullptr);

 private:
  Controller *controller_;
  MazeWidget *maze_widget_;
  MazeControlPanel *maze_ctrl_panel_;
};

#endif  // VIEW_MAZE_MAZEWINDOW_H_
