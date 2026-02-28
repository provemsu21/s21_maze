#ifndef MODEL_INCLUDE_MAZE_SOLVER_H_
#define MODEL_INCLUDE_MAZE_SOLVER_H_

#include "matrix.h"
#include "maze.h"
#include "point.h"

using Path = std::vector<Point>;

/// @brief Решатель лабиринта методом обхода в ширину (BFS).
/// @details Гарантирует нахождение кратчайшего пути.
///          Не изменяет исходный лабиринт.
class MazeSolver {
 private:
  const Maze &maze_;
  bool isValidMove(size_t from_row, size_t from_col, size_t to_row,
                   size_t to_col) const;
  Path reconstructPath(const Matrix<Point> &parent, const Point &start,
                       const Point &end) const;

 public:
  explicit MazeSolver(const Maze &maze) : maze_(maze) {}
  Path solveMaze(const Point &start, const Point &end) const;
};

#endif  // MODEL_INCLUDE_MAZE_SOLVER_H_
