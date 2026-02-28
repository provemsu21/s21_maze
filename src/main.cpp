#include <QApplication>

#include "controller/controller.h"
#include "model/include/cave.h"
#include "model/include/maze.h"
#include "model/include/model.h"
#include "view/include/mainwindow.h"

int main() {
  int argc = 0;
  char **argv = nullptr;
  QApplication app(argc, argv);

  Model model;
  Controller controller(&model);
  MainWindow mw(&controller);

  mw.show();

  return app.exec();
}
