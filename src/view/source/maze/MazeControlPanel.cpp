#include "../../include/maze/MazeControlPanel.h"
#include "../../../controller/controller.h"
#include "../../../model/include/point.h"
#include "QtWidgets/qboxlayout.h"
#include "QtWidgets/qfiledialog.h"
#include "QtWidgets/qgroupbox.h"
#include "QtWidgets/qmessagebox.h"
#include "QtWidgets/qspinbox.h"
#include "QtWidgets/qwidget.h"
#include <QDebug>
#include <QFileDialog>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <exception>

MazeControlPanel::MazeControlPanel(Controller *ctrl, QWidget *parent)
    : QWidget(parent), ctrl_(ctrl) {
  setFixedWidth(280);
  setupUI();
}

void MazeControlPanel::setupUI() {
  QVBoxLayout *main_layout = new QVBoxLayout(this);
  main_layout->setAlignment(Qt::AlignTop);

  QGroupBox *gen_group = new QGroupBox(tr("Generate"));
  QVBoxLayout *gen_layout = new QVBoxLayout(gen_group);

  QHBoxLayout *rows_layout = new QHBoxLayout();
  rows_layout->addWidget(new QLabel(tr("Rows: ")));
  genRowsSpin_ = new QSpinBox();
  genRowsSpin_->setRange(1, 50);
  genRowsSpin_->setValue(10);
  rows_layout->addWidget(genRowsSpin_);
  gen_layout->addLayout(rows_layout);

  QHBoxLayout *cols_layout = new QHBoxLayout();
  cols_layout->addWidget(new QLabel(tr("Cols: ")));
  genColsSpin_ = new QSpinBox();
  genColsSpin_->setRange(1, 50);
  genColsSpin_->setValue(10);
  cols_layout->addWidget(genColsSpin_);
  gen_layout->addLayout(cols_layout);

  generateBtn_ = new QPushButton(tr("Generate"));

  gen_layout->addWidget(generateBtn_);

  QGroupBox *file_group = new QGroupBox(tr("File"));
  QVBoxLayout *file_layout = new QVBoxLayout(file_group);
  loadBtn_ = new QPushButton("Load");
  saveBtn_ = new QPushButton("Save");
  file_layout->addWidget(loadBtn_);
  file_layout->addWidget(saveBtn_);

  QGroupBox *solve_group = new QGroupBox(tr("Solve"));
  QVBoxLayout *solve_layout = new QVBoxLayout(solve_group);

  QHBoxLayout *start_row_layout = new QHBoxLayout();
  start_row_layout->addWidget(new QLabel(tr("Start row:")));
  solStartRowsSpin_ = new QSpinBox();
  solStartRowsSpin_->setRange(0, 49);
  start_row_layout->addWidget(solStartRowsSpin_);
  solve_layout->addLayout(start_row_layout);

  QHBoxLayout *start_col_layout = new QHBoxLayout();
  start_col_layout->addWidget(new QLabel(tr("Start col:")));
  solStartColsSpin_ = new QSpinBox();
  solStartColsSpin_->setRange(0, 49);
  start_col_layout->addWidget(solStartColsSpin_);
  solve_layout->addLayout(start_col_layout);

  QHBoxLayout *end_row_layout = new QHBoxLayout();
  end_row_layout->addWidget(new QLabel(tr("End row:  ")));
  solEndRowsSpin_ = new QSpinBox();
  solEndRowsSpin_->setRange(0, 49);
  end_row_layout->addWidget(solEndRowsSpin_);
  solve_layout->addLayout(end_row_layout);

  QHBoxLayout *end_col_layout = new QHBoxLayout();
  end_col_layout->addWidget(new QLabel(tr("End col:  ")));
  solEndColsSpin_ = new QSpinBox();
  solEndColsSpin_->setRange(0, 49);
  end_col_layout->addWidget(solEndColsSpin_);
  solve_layout->addLayout(end_col_layout);

  solveBtn_ = new QPushButton(tr("Find Path"));
  solve_layout->addWidget(solveBtn_);

  main_layout->addWidget(gen_group);
  main_layout->addWidget(file_group);
  main_layout->addWidget(solve_group);
  main_layout->addStretch();

  connect(generateBtn_, &QPushButton::clicked, this,
          &MazeControlPanel::onGenerateClicked);
  connect(loadBtn_, &QPushButton::clicked, this,
          &MazeControlPanel::onLoadClicked);
  connect(saveBtn_, &QPushButton::clicked, this,
          &MazeControlPanel::onSaveClicked);
  connect(solveBtn_, &QPushButton::clicked, this,
          &MazeControlPanel::onSolveClicked);
}

#include "../../../model/include/maze.h"

void printMaze() {}

void MazeControlPanel::onGenerateClicked() {
  try {
    ctrl_->generateMaze(genRowsSpin_->value(), genColsSpin_->value());

    const Maze *maze = ctrl_->getMaze();
    if (maze) {
      size_t rows = maze->getRows();
      size_t cols = maze->getCols();

      qDebug() << "=== Right Walls ===";
      for (size_t i = 0; i < rows; ++i) {
        QString row_str;
        for (size_t j = 0; j < cols; ++j) {
          row_str += maze->hasRightWall(i, j) ? "1 " : "0 ";
        }
        qDebug() << row_str;
      }

      qDebug() << "=== Bottom Walls ===";
      for (size_t i = 0; i < rows; ++i) {
        QString row_str;
        for (size_t j = 0; j < cols; ++j) {
          row_str += maze->hasBottomWall(i, j) ? "1 " : "0 ";
        }
        qDebug() << row_str;
      }
    }

    emit mazeUpdated();
  } catch (std::exception &e) {
    QMessageBox::critical(this, "Error", e.what());
  }
}

void MazeControlPanel::onLoadClicked() {
  QString path =
      QFileDialog::getOpenFileName(this, "Open Maze", "", "Text Files (*.txt)");
  if (path.isEmpty())
    return;
  try {
    ctrl_->loadMazeFromFile(path.toStdString());
    emit mazeUpdated();
  } catch (const std::exception &e) {
    QMessageBox::critical(this, "Error", e.what());
  }
}

void MazeControlPanel::onSaveClicked() {
  QString path =
      QFileDialog::getSaveFileName(this, "Save Maze", "", "Text Files (*.txt)");
  if (path.isEmpty())
    return;
  try {
    ctrl_->saveMazeToFile(path.toStdString());
  } catch (std::exception &e) {
    QMessageBox::critical(this, "Error", e.what());
  }
}

void MazeControlPanel::onSolveClicked() {
  Point start{static_cast<size_t>(solStartRowsSpin_->value()),
              static_cast<size_t>(solStartColsSpin_->value())};
  Point end{static_cast<size_t>(solEndRowsSpin_->value()),
            static_cast<size_t>(solEndColsSpin_->value())};
  ctrl_->solveMaze(start, end);
  emit mazeSolved();
}
