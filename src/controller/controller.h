#ifndef CONTROLLER_CONTROLLER_H_
#define CONTROLLER_CONTROLLER_H_

#include <memory>
#include <vector>

class Model;
struct Point;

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

  std::unique_ptr<Model> model_;

  RenderParams maze_render_params_;
  RenderParams cave_render_params_;

public:
  explicit Controller(std::unique_ptr<Model> model);
  void loadMazeFromFile(const std::string &filepath);
  void saveMazeToFile(const std::string &filepath);
  void generateMaze(size_t i, size_t j);
  void solveMaze(const Point &start, const Point &end);

  void loadCaveFromFile(const std::string &filepath);
  void saveCaveToFile(const std::string &filepath);
  void generateCave(size_t i, size_t j, int aliveFact, int deathFact,
                    int spawnFact);
  void updateCave();

  const Path &getSolutionPath();

  void calculateMazeRenderParams();
  void calculateCaveRenderParams();

  const RenderParams &getMazeRenderParams() const {
    return maze_render_params_;
  }
  const RenderParams &getCaveRenderParams() const {
    return cave_render_params_;
  }
};

#endif // CONTROLLER_CONTROLLER_H_
