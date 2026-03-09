#include "server.h"

#include "../controller/controller.h"
#include "../model/include/cave.h"
#include "../model/include/maze.h"
#include "../model/include/model.h"
#include "httplib.h"

int main() {
  Model model;
  Controller controller(&model);

  httplib::Server svr;

  svr.set_mount_point("/", "./http/templates");

  Server server(&controller);
  server.setupRoutes(svr);

  std::cout << "Сервер запущен: http://localhost:8080/" << std::endl;
  std::cout << "Ctrl+C для остановки" << std::endl;

  svr.listen("localhost", 8080);

  return 0;
}

void Server::handleMazeGenerate(auto& req, auto& res) {
  try {
    int rows = std::stoi(req.get_param_value("rows"));
    int cols = std::stoi(req.get_param_value("cols"));

    controller_->generateMaze(rows, cols);

    const Maze* maze = controller_->getMaze();

    std::vector<std::vector<bool>> rightWalls, bottomWalls;
    for (size_t i = 0; i < maze->getRows(); ++i) {
      std::vector<bool> rowRight, rowBottom;
      for (size_t j = 0; j < maze->getCols(); ++j) {
        rowRight.push_back(maze->hasRightWall(i, j));
        rowBottom.push_back(maze->hasBottomWall(i, j));
      }
      rightWalls.push_back(rowRight);
      bottomWalls.push_back(rowBottom);
    }

    nlohmann::json j;

    j["rightWalls"] = rightWalls;
    j["bottomWalls"] = bottomWalls;

    controller_->calculateMazeRenderParams();

    j["rows"] = maze->getRows();
    j["cols"] = maze->getCols();
    j["rightWalls"] = rightWalls;
    j["bottomWalls"] = bottomWalls;

    auto& params = controller_->getMazeRenderParams();
    j["renderParams"] = {{"cellWidth", params.cellWidth},
                         {"cellHeight", params.cellHeight},
                         {"wallThickness", params.wallThickness},
                         {"solutionLineWidth", params.solutionLineWidth},
                         {"windowWidth", params.windowWidth},
                         {"windowHeight", params.windowHeight}};

    res.set_content(j.dump(2), "application/json");
  } catch (const std::exception& e) {
    res.status = 400;
    nlohmann::json error = {{"error", e.what()}};
    res.set_content(error.dump(), "application/json");
  }
}

void Server::handleMazeLoad(auto& req, auto& res) {
  try {
    std::string file = req.get_param_value("file");

    controller_->loadMazeFromFile(file);

    sendMazeData(res);
  } catch (const std::exception& e) {
    res.status = 400;
    nlohmann::json error = {{"error", e.what()}};
    res.set_content(error.dump(), "application/json");
  }
}

void Server::handleMazeSave(auto& req, auto& res) {
  try {
    std::string file = req.get_param_value("file");

    controller_->saveMazeToFile(file);

    nlohmann::json success = {{"success", true}};
    res.set_content(success.dump(), "application/json");
  } catch (const std::exception& e) {
    res.status = 500;
    nlohmann::json error = {{"error", e.what()}};
    res.set_content(error.dump(), "application/json");
  }
}

void Server::handleMazeSolve(auto& req, auto& res) {
  try {
    Point start{
        static_cast<size_t>(std::stoul(req.get_param_value("startRow"))),
        static_cast<size_t>(std::stoul(req.get_param_value("startCol")))};
    Point end{static_cast<size_t>(std::stoul(req.get_param_value("endRow"))),
              static_cast<size_t>(std::stoul(req.get_param_value("endCol")))};

    controller_->solveMaze(start, end);

    const Path& solution = controller_->getSolutionPath();

    nlohmann::json path = nlohmann::json::array();

    for (const auto& point : solution) {
      path.push_back({{"row", point.i}, {"col", point.j}});
    }

    nlohmann::json j;
    j["path"] = path;
    res.set_content(j.dump(2), "application/json");
  } catch (const std::exception& e) {
    res.status = 400;
    nlohmann::json error = {{"error", e.what()}};
    res.set_content(error.dump(), "application/json");
  }
}

void Server::sendMazeData(auto& res) {
  if (!controller_->hasMaze()) {
    res.status = 404;
    return;
  }

  const Maze* maze = controller_->getMaze();

  nlohmann::json j;
  j["rows"] = maze->getRows();
  j["cols"] = maze->getCols();

  std::vector<std::vector<bool>> rightWalls, bottomWalls;
  for (size_t i = 0; i < maze->getRows(); ++i) {
    std::vector<bool> rowRight, rowBottom;
    for (size_t j = 0; j < maze->getCols(); ++j) {
      rowRight.push_back(maze->hasRightWall(i, j));
      rowBottom.push_back(maze->hasBottomWall(i, j));
    }
    rightWalls.push_back(rowRight);
    bottomWalls.push_back(rowBottom);
  }

  j["rightWalls"] = rightWalls;
  j["bottomWalls"] = bottomWalls;

  auto& params = controller_->getMazeRenderParams();
  j["renderParams"] = {{"cellWidth", params.cellWidth},
                       {"cellHeight", params.cellHeight},
                       {"wallThickness", params.wallThickness},
                       {"solutionLineWidth", params.solutionLineWidth},
                       {"windowWidth", params.windowWidth},
                       {"windowHeight", params.windowHeight}};

  res.set_content(j.dump(2), "application/json");
}

void Server::handleCaveGenerate(auto& req, auto& res) {
  try {
    int rows = std::stoi(req.get_param_value("rows"));
    int cols = std::stoi(req.get_param_value("cols"));
    int alive = std::stoi(req.get_param_value("alive"));
    int death = std::stoi(req.get_param_value("death"));
    int spawn = std::stoi(req.get_param_value("spawn"));

    controller_->generateCave(rows, cols, alive, death, spawn);

    sendCaveData(res);
  } catch (const std::exception& e) {
    res.status = 400;
    nlohmann::json error = {{"error", e.what()}};
    res.set_content(error.dump(), "application/json");
  }
}

void Server::handleCaveLoad(auto& req, auto& res) {
  try {
    std::string file = req.get_param_value("file");

    controller_->loadCaveFromFile(file);

    sendCaveData(res);
  } catch (const std::exception& e) {
    res.status = 400;
    nlohmann::json error = {{"error", e.what()}};
    res.set_content(error.dump(), "application/json");
  }
}

void Server::handleCaveSave(auto& req, auto& res) {
  try {
    std::string file = req.get_param_value("file");

    controller_->saveCaveToFile(file);

    nlohmann::json success = {{"success", true}};
    res.set_content(success.dump(), "application/json");
  } catch (const std::exception& e) {
    res.status = 500;
    nlohmann::json error = {{"error", e.what()}};
    res.set_content(error.dump(), "application/json");
  }
}

void Server::handleCaveStep(auto&, auto& res) {
  try {
    controller_->updateCave();

    sendCaveData(res);
  } catch (const std::exception& e) {
    res.status = 400;
    nlohmann::json error = {{"error", e.what()}};
    res.set_content(error.dump(), "application/json");
  }
}

void Server::sendCaveData(auto& res) {
  if (!controller_->hasCave()) {
    res.status = 404;
    return;
  }

  controller_->calculateCaveRenderParams();

  const Cave* cave = controller_->getCave();

  nlohmann::json j;
  j["rows"] = cave->getRows();
  j["cols"] = cave->getCols();
  std::vector<std::vector<int>> grid(cave->getRows(),
                                     std::vector<int>(cave->getCols()));
  for (size_t i = 0; i < cave->getRows(); ++i) {
    for (size_t j = 0; j < cave->getCols(); ++j) {
      grid[i][j] = cave->getCave().at(i, j);
    }
  }
  j["grid"] = grid;

  auto& params = controller_->getCaveRenderParams();
  j["renderParams"] = {{"cellWidth", params.cellWidth},
                       {"cellHeight", params.cellHeight},
                       {"wallThickness", params.wallThickness},
                       {"solutionLineWidth", params.solutionLineWidth},
                       {"windowWidth", params.windowWidth},
                       {"windowHeight", params.windowHeight}};

  res.set_content(j.dump(2), "application/json");
}