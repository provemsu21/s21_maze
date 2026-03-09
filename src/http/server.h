#ifndef MAZE_SERVER_H
#define MAZE_SERVER_H

#include <nlohmann/json.hpp>

#include "../controller/controller.h"
#include "../model/include/maze.h"
#include "../model/include/point.h"
#include "httplib.h"

class Server {
 public:
  Server(Controller* ctrl) : controller_(ctrl) {}

  void setupRoutes(httplib::Server& svr) {
    svr.Get("/api/maze/generate",
            [this](auto& req, auto& res) { handleMazeGenerate(req, res); });
    svr.Get("/api/maze/load",
            [this](auto& req, auto& res) { handleMazeLoad(req, res); });
    svr.Post("/api/maze/save",
             [this](auto& req, auto& res) { handleMazeSave(req, res); });
    svr.Get("/api/maze/solve",
            [this](auto& req, auto& res) { handleMazeSolve(req, res); });

    svr.Get("/api/cave/generate",
            [this](auto& req, auto& res) { handleCaveGenerate(req, res); });
    svr.Get("/api/cave/load",
            [this](auto& req, auto& res) { handleCaveLoad(req, res); });
    svr.Post("/api/cave/save",
             [this](auto& req, auto& res) { handleCaveSave(req, res); });
    svr.Post("/api/cave/step",
             [this](auto& req, auto& res) { handleCaveStep(req, res); });
  }

 private:
  Controller* controller_;

  void handleMazeGenerate(auto& req, auto& res);
  void handleMazeLoad(auto& req, auto& res);
  void handleMazeSave(auto& req, auto& res);
  void handleMazeSolve(auto& req, auto& res);
  void sendMazeData(auto& res);
  void sendMazeRenderParams(auto& res);

  void handleCaveGenerate(auto& req, auto& res);
  void handleCaveLoad(auto& req, auto& res);
  void handleCaveSave(auto& req, auto& res);
  void handleCaveStep(auto&, auto& res);
  void sendCaveData(auto& res);
};

#endif
