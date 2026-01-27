#ifndef MODEL_INCLUDE_MAZE_SOLVER_H_
#define MODEL_INCLUDE_MAZE_SOLVER_H_

#include "matrix.h"
#include "maze.h"

struct Point {
  size_t i, j;
  bool operator==(const Point &oth) const { return i == oth.i && j == oth.j; }
  bool operator!=(const Point &oth) const { return i != oth.i || j != oth.j; }
};

using Path = std::vector<Point>;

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

#endif // MODEL_INCLUDE_MAZE_SOLVER_H_
