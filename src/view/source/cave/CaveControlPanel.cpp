#include "../../include/cave/CaveControlPanel.h"
#include "../../../controller/controller.h"
#include <QFileDialog>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>
#include <QVBoxLayout>
#include <exception>

CaveControlPanel::CaveControlPanel(Controller *ctrl, QWidget *parent)
    : QWidget(parent), ctrl_(ctrl) {
  setFixedWidth(280);
  timer_ = new QTimer(this);
  connect(timer_, &QTimer::timeout, this, &CaveControlPanel::onTimerTick);
  setupUI();
}

void CaveControlPanel::setupUI() {
  QVBoxLayout *main_layout = new QVBoxLayout(this);

  main_layout->setAlignment(Qt::AlignTop);

  QGroupBox *gen_group = new QGroupBox(tr("Generate"));

  QVBoxLayout *gen_layout = new QVBoxLayout(gen_group);

  QHBoxLayout *rows_layout = new QHBoxLayout();
  rows_layout->addWidget(new QLabel(tr("Rows:")));

  genRowsSpin_ = new QSpinBox();
  genRowsSpin_->setRange(1, 50);
  genRowsSpin_->setValue(10);
  rows_layout->addWidget(genRowsSpin_);
  gen_layout->addLayout(rows_layout);

  QHBoxLayout *cols_layout = new QHBoxLayout();
  cols_layout->addWidget(new QLabel(tr("Cols:")));
  genColsSpin_ = new QSpinBox();
  genColsSpin_->setRange(1, 50);
  genColsSpin_->setValue(10);
  cols_layout->addWidget(genColsSpin_);
  gen_layout->addLayout(cols_layout);

  QHBoxLayout *alive_layout = new QHBoxLayout();
  alive_layout->addWidget(new QLabel(tr("Alive factor (0-7):")));
  aliveFactorSpin_ = new QSpinBox();
  aliveFactorSpin_->setRange(0, 7);
  aliveFactorSpin_->setValue(4);
  alive_layout->addWidget(aliveFactorSpin_);
  gen_layout->addLayout(alive_layout);

  QHBoxLayout *death_layout = new QHBoxLayout();
  death_layout->addWidget(new QLabel(tr("Death factor (0-7):")));
  deathFactorSpin_ = new QSpinBox();
  deathFactorSpin_->setRange(0, 7);
  deathFactorSpin_->setValue(3);
  death_layout->addWidget(deathFactorSpin_);
  gen_layout->addLayout(death_layout);

  QHBoxLayout *spawn_layout = new QHBoxLayout();
  spawn_layout->addWidget(new QLabel(tr("Spawn chance (10-90%):")));
  spawnFactorSpin_ = new QSpinBox();
  spawnFactorSpin_->setRange(10, 90);
  spawnFactorSpin_->setValue(45);

  spawn_layout->addWidget(spawnFactorSpin_);
  gen_layout->addLayout(spawn_layout);

  generateBtn_ = new QPushButton(tr("Generate"));
  gen_layout->addWidget(generateBtn_);

  QGroupBox *file_group = new QGroupBox(tr("File"));
  QVBoxLayout *file_layout = new QVBoxLayout(file_group);

  loadBtn_ = new QPushButton(tr("Load"));
  saveBtn_ = new QPushButton(tr("Save"));

  file_layout->addWidget(loadBtn_);
  file_layout->addWidget(saveBtn_);
  QGroupBox *sim_group = new QGroupBox(tr("Simulation"));

  QVBoxLayout *sim_layout = new QVBoxLayout(sim_group);

  stepBtn_ = new QPushButton(tr("Next Step"));

  autoBtn_ = new QPushButton(tr("Start Auto"));
  QHBoxLayout *interval_layout = new QHBoxLayout();
  interval_layout->addWidget(new QLabel(tr("Interval (ms):")));

  intervalSpin_ = new QSpinBox();
  intervalSpin_->setRange(50, 10000);
  intervalSpin_->setValue(500);
  intervalSpin_->setSingleStep(50);
  interval_layout->addWidget(intervalSpin_);

  sim_layout->addWidget(stepBtn_);
  sim_layout->addLayout(interval_layout);
  sim_layout->addWidget(autoBtn_);
  main_layout->addWidget(gen_group);

  main_layout->addWidget(file_group);
  main_layout->addWidget(sim_group);
  main_layout->addStretch();

  connect(generateBtn_, &QPushButton::clicked, this,
          &CaveControlPanel::onGenerateClicked);
  connect(loadBtn_, &QPushButton::clicked, this,
          &CaveControlPanel::onLoadClicked);
  connect(saveBtn_, &QPushButton::clicked, this,
          &CaveControlPanel::onSaveClicked);
  connect(stepBtn_, &QPushButton::clicked, this,
          &CaveControlPanel::onStepClicked);
  connect(autoBtn_, &QPushButton::clicked, this,
          &CaveControlPanel::onAutoToggled);
  connect(intervalSpin_, QOverload<int>::of(&QSpinBox::valueChanged), this,
          [this](int value) {
            if (autoRunning_) {
              timer_->setInterval(value);
            }
          });
}

void CaveControlPanel::onGenerateClicked() {
  try {
    ctrl_->generateCave(static_cast<size_t>(genRowsSpin_->value()),
                        static_cast<size_t>(genColsSpin_->value()),
                        aliveFactorSpin_->value(), deathFactorSpin_->value(),
                        spawnFactorSpin_->value());
    emit caveUpdated();
  } catch (const std::exception &e) {
    QMessageBox::critical(this, "Error", e.what());
  }
}

void CaveControlPanel::onLoadClicked() {
  QString path =
      QFileDialog::getOpenFileName(this, "Open Cave", "", "Text Files (*.txt)");
  if (path.isEmpty())
    return;

  try {
    ctrl_->loadCaveFromFile(path.toStdString());
    emit caveUpdated();
  } catch (const std::exception &e) {
    QMessageBox::critical(this, "Error", e.what());
  }
}

void CaveControlPanel::onSaveClicked() {
  QString path =
      QFileDialog::getSaveFileName(this, "Save Cave", "", "Text Files (*.txt)");
  if (path.isEmpty())
    return;

  try {
    ctrl_->saveCaveToFile(path.toStdString());
  } catch (const std::exception &e) {
    QMessageBox::critical(this, "Error", e.what());
  }
}

void CaveControlPanel::onStepClicked() {
  if (!ctrl_->hasCave())
    return;

  ctrl_->updateCave();

  emit caveUpdated();
}

void CaveControlPanel::onAutoToggled() {
  if (!autoRunning_) {

    autoRunning_ = true;
    autoBtn_->setText(tr("Stop Auto"));

    timer_->start(intervalSpin_->value());

  } else {
    autoRunning_ = false;
    autoBtn_->setText(tr("Start Auto"));

    timer_->stop();
  }
}

void CaveControlPanel::onTimerTick() {

  if (!ctrl_->hasCave()) {
    timer_->stop();
    autoRunning_ = false;
    autoBtn_->setText(tr("Start Auto"));
    return;
  }

  ctrl_->updateCave();

  emit caveUpdated();
}
