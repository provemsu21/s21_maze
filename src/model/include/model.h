#ifndef MODEL_INCLUDE_MODEL_H_
#define MODEL_INCLUDE_MODEL_H_

#include <memory>
#include <string>
#include <vector>

#include "point.h"

class Maze;
class Cave;

using Path = std::vector<Point>;

/// @brief Слой модели (MVC): хранит состояние лабиринта, пещеры и текущего
/// пути.
/// @details Владеет объектами Maze и Cave через unique_ptr.
///          Все операции с лабиринтом сбрасывают текущий путь решения.
class Model {
 private:
  std::unique_ptr<Maze> maze_;
  std::unique_ptr<Cave> cave_;

  Path curSolutionPath_;

 public:
  void loadMazeFromFile(const std::string &filepath);
  void saveMazeToFile(const std::string &filepath);
  void generateMaze(size_t i, size_t j);
  void solveMaze(const Point &start, const Point &end);

  void loadCaveFromFile(const std::string &filepath);
  void saveCaveToFile(const std::string &filepath);
  void generateCave(size_t i, size_t j, int aliveFact, int deathFact,
                    int spawnFact);
  void updateCave();

  const Path &getSolutionPath() const { return curSolutionPath_; }
  void resetSolutionPath();

  const Maze *getMaze() const { return maze_.get() ? maze_.get() : nullptr; }
  const Cave *getCave() const { return cave_.get() ? cave_.get() : nullptr; }

  bool hasMaze() const { return maze_.get() != nullptr; }
  bool hasCave() const { return cave_.get() != nullptr; }

  ~Model();
};

#endif  // MODEL_INCLUDE_MODEL_H_
