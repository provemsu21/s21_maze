#ifndef MAZE_SERVER_H
#define MAZE_SERVER_H

#include <nlohmann/json.hpp>

#include "../controller/controller.h"
#include "../model/include/maze.h"
#include "../model/include/point.h"
#include "httplib.h"

class MazeServer {
 public:
  MazeServer(Controller* ctrl) : controller_(ctrl) {}

  void setupRoutes(httplib::Server& svr) {
    svr.Get("/api/maze/generate",
            [this](const httplib::Request& req, httplib::Response& res) {
              handleGenerate(req, res);
            });

    svr.Get("/api/maze/load",
            [this](const httplib::Request& req, httplib::Response& res) {
              handleLoad(req, res);
            });

    svr.Get("/api/maze/load",
            [this](const httplib::Request& req, httplib::Response& res) {
              handleSave(req, res);
            });
    svr.Get("/api/maze/solve",
            [this](const httplib::Request& req, httplib::Response& res) {
              handleSolve(req, res);
            });
  }

 private:
  Controller* controller_;

  void handleGenerate(const httplib::Request& req, httplib::Response& res) {
    try {
      int rows = std::stoi(req.get_param_value("rows"));
      int cols = std::stoi(req.get_param_value("cols"));

      controller_->generateMaze(rows, cols);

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

      res.set_content(j.dump(2), "application/json");
    } catch (const std::exception& e) {
      res.status = 400;
      nlohmann::json error = {{"error", e.what()}};
      res.set_content(error.dump(), "application/json");
    }
  }

  void handleLoad(const httplib::Request& req, httplib::Response& res) {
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

  void handleSave(const httplib::Request& req, httplib::Response& res) {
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

  void handleSolve(const httplib::Request& req, httplib::Response& res) {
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

  void sendMazeData(httplib::Response& res) {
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
    res.set_content(j.dump(2), "application/json");
  }
};

#endif
