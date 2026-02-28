#ifndef VIEW_INCLUDE_MAZE_MAZECONTROLPANEL_H_
#define VIEW_INCLUDE_MAZE_MAZECONTROLPANEL_H_

#include <QWidget>

class QSpinBox;
class QPushButton;
class Controller;

/// @brief Панель управления лабиринтом: генерация, загрузка/сохранение,
/// решение.
class MazeControlPanel : public QWidget {
  Q_OBJECT

 public:
  explicit MazeControlPanel(Controller *ctrl, QWidget *parent = nullptr);

 signals:
  void mazeUpdated();
  void mazeSolved();

 private slots:
  void onGenerateClicked();
  void onLoadClicked();
  void onSaveClicked();
  void onSolveClicked();

 private:
  void setupUI();

  Controller *ctrl_;

  QPushButton *generateBtn_;
  QPushButton *loadBtn_;
  QPushButton *saveBtn_;
  QPushButton *solveBtn_;

  QSpinBox *genRowsSpin_;
  QSpinBox *genColsSpin_;

  QSpinBox *solStartRowsSpin_;
  QSpinBox *solStartColsSpin_;
  QSpinBox *solEndRowsSpin_;
  QSpinBox *solEndColsSpin_;
};

#endif  // VIEW_INCLUDE_MAZE_MAZECONTROLPANEL_H_
