#ifndef VIEW_INCLUDE_CAVE_CAVECONTROLPANEL_H_
#define VIEW_INCLUDE_CAVE_CAVECONTROLPANEL_H_

#include <QWidget>

class QSpinBox;
class QPushButton;
class QTimer;
class Controller;

/// @brief Панель управления пещерой: генерация, загрузка/сохранение, симуляция.
/// @details Поддерживает ручной пошаговый режим и автоматический
///          с настраиваемым интервалом (50–10000 мс).
class CaveControlPanel : public QWidget {
  Q_OBJECT

 public:
  explicit CaveControlPanel(Controller *ctrl, QWidget *parent = nullptr);

 signals:
  void caveUpdated();

 private slots:
  void onGenerateClicked();
  void onLoadClicked();
  void onSaveClicked();
  void onStepClicked();
  void onAutoToggled();
  void onTimerTick();

 private:
  void setupUI();

  Controller *ctrl_;

  QPushButton *generateBtn_;
  QPushButton *loadBtn_;
  QPushButton *saveBtn_;
  QPushButton *stepBtn_;
  QPushButton *autoBtn_;

  QSpinBox *genRowsSpin_;
  QSpinBox *genColsSpin_;

  QSpinBox *aliveFactorSpin_;
  QSpinBox *deathFactorSpin_;
  QSpinBox *spawnFactorSpin_;
  QSpinBox *intervalSpin_;
  QTimer *timer_;

  bool autoRunning_ = false;
};

#endif  // VIEW_INCLUDE_CAVE_CAVECONTROLPANEL_H_
