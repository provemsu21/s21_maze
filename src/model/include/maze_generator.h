#ifndef MODEL_INCLUDE_MAZE_GENERATOR_H_
#define MODEL_INCLUDE_MAZE_GENERATOR_H_

#include "matrix.h"
#include "maze.h"

/// @brief Генератор идеального лабиринта алгоритмом Эллера.
/// @details Идеальный лабиринт — между любыми двумя ячейками существует
///          ровно один путь. Алгоритм строит лабиринт построчно за O(n*m).
class MazeEllerGenerator {
 private:
  size_t rows_, cols_;
  Matrix<int> right_walls_;
  Matrix<int> bottom_walls_;
  Matrix<int> sets_;
  int current_set_number_ = 0;

  int generateChoice();
  void mergeSets(size_t row, int old_set, int new_set);
  void mergeNeighbors(size_t row);
  void createDownPass(size_t row);
  void assignSets(size_t dest_row);
  void initFirstRow();
  void initLastRow();

 public:
  Maze generateMaze(size_t i, size_t j);
};

#endif  // MODEL_INCLUDE_MAZE_GENERATOR_H_
