#include "../controller/controller.h"
#include "../model/include/cave.h"
#include "../model/include/maze.h"
#include "../model/include/model.h"
#include "MazeServer.h"
#include "httplib.h"

int main() {
  Model model;
  Controller controller(&model);

  httplib::Server svr;

  svr.set_mount_point("/", "./http/templates");

  MazeServer mazeServer(&controller);
  mazeServer.setupRoutes(svr);

  std::cout << "Сервер запущен: http://localhost:8080/" << std::endl;
  std::cout << "Ctrl+C для остановки" << std::endl;

  svr.listen("localhost", 8080);

  return 0;
}