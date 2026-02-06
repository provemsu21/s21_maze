#ifndef CONTROLLER_CONTROLLER_H_
#define CONTROLLER_CONTROLLER_H_

#include "../model/include/cave.h"
#include "../model/include/maze.h"
#include "../model/include/point.h"
#include <optional>
#include <string>

enum class UserAction;

using Path = std::vector<Point>;

struct RenderParams {
  int cellWidth;
  int cellHeight;
  int windowWidth;
  int windowHeight;
  int wallThickness;
  int solutionLineWidth;
};

class Controller {
private:
  static constexpr int MAZE_WINDOW_WIDTH = 500;
  static constexpr int MAZE_WINDOW_HEIGHT = 500;
  static constexpr int MAZE_WALL_THICKNESS = 2;
  static constexpr int MAZE_SOLUTION_LINE_WIDTH = 1;

  static constexpr int CAVE_WINDOW_WIDTH = 500;
  static constexpr int CAVE_WINDOW_HEIGHT = 500;
  static constexpr int CAVE_WALL_THICKNESS = 2;
  static constexpr int CAVE_SOLUTION_LINE_WIDTH = 1;

  RenderParams maze_render_params_;
  RenderParams cave_render_params_;

  Path currentPath_;

  std::optional<Maze> maze_;
  std::optional<Cave> cave_;

public:
  void calculateMazeRenderParams();
  void loadMazeFromFile(const std::string &filepath);
  void saveMazeToFile(const std::string &filepath);
  void generateMaze(size_t i, size_t j);
  void solveMaze(const Point &start, const Point &end);

  void calculateCaveRenderParams();
  void loadCaveFromFile(const std::string &filepath);
  void saveCaveToFile(const std::string &filepath);
  void generateCave(size_t i, size_t j, int aliveFact, int deathFact,
                    int spawnFact);
  void updateCave();

  const RenderParams &getMazeRenderParams() const {
    return maze_render_params_;
  }
  const RenderParams &getCaveRenderParams() const {
    return cave_render_params_;
  }
  const Path &getCurrentPath() const { return currentPath_; }
};

#endif // CONTROLLER_CONTROLLER_H_
