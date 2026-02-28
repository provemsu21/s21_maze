#ifndef CONTROLLER_CONTROLLER_H_
#define CONTROLLER_CONTROLLER_H_

#include <memory>
#include <vector>

class Maze;
class Cave;
class Model;
struct Point;

using Path = std::vector<Point>;

/// @brief Параметры отрисовки сетки (размеры ячеек, толщины линий).
struct RenderParams {
  int cellWidth;
  int cellHeight;
  int windowWidth;
  int windowHeight;
  int wallThickness;
  int solutionLineWidth;
};

/// @brief Слой контроллера (MVC): связывает модель и представление.
/// @details Пересчитывает RenderParams при каждом изменении данных.
///          Окно отрисовки фиксировано: 500×500 пикселей.
class Controller {
 private:
  static constexpr int MAZE_WINDOW_WIDTH = 500;
  static constexpr int MAZE_WINDOW_HEIGHT = 500;
  static constexpr int MAZE_WALL_THICKNESS = 2;
  static constexpr int MAZE_SOLUTION_LINE_WIDTH = 1;

  static constexpr int CAVE_WINDOW_WIDTH = 500;
  static constexpr int CAVE_WINDOW_HEIGHT = 500;
  static constexpr int CAVE_WALL_THICKNESS = 0;
  static constexpr int CAVE_SOLUTION_LINE_WIDTH = 0;

  Model *model_;

  RenderParams maze_render_params_;  // TODO
  RenderParams cave_render_params_;

 public:
  explicit Controller(Model *model);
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

  bool hasMaze() const;
  bool hasCave() const;

  const Maze *getMaze() const;
  const Cave *getCave() const;

  int getMazeWindowWidth() const { return MAZE_WINDOW_WIDTH; }
  int getMazeWindowHeight() const { return MAZE_WINDOW_HEIGHT; }
  int getMazeWallThickness() const { return MAZE_WALL_THICKNESS; }
  int getMazeSolutionLineWidth() const { return MAZE_SOLUTION_LINE_WIDTH; }

  int getCaveWindowWidth() const { return CAVE_WINDOW_WIDTH; }
  int getCaveWindowHeight() const { return CAVE_WINDOW_HEIGHT; }
  int getCaveWallThickness() const { return CAVE_WALL_THICKNESS; }
  int getCaveSolutionLineWidth() const { return CAVE_SOLUTION_LINE_WIDTH; }
};

#endif  // CONTROLLER_CONTROLLER_H_
