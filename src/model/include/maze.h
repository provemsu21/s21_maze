#ifndef MODEL_INCLUDE_MAZE_H_
#define MODEL_INCLUDE_MAZE_H_

#include "matrix.h"

class Maze {
private:
  Matrix right_walls_;
  Matrix bottom_walls_;

public:
  Maze(const Matrix &r_walls, const Matrix &b_walls)
      : right_walls_(r_walls), bottom_walls_(b_walls) {}

  Maze(Matrix &&r_walls, Matrix &&b_walls)
      : right_walls_(std::move(r_walls)), bottom_walls_(std::move(b_walls)) {}

  Maze(size_t rows, size_t cols)
      : right_walls_(rows, cols), bottom_walls_(rows, cols) {}

  const Matrix &getRightWalls() const { return right_walls_; }
  const Matrix &getBottomWalls() const { return bottom_walls_; }

  bool hasRightWall(size_t i, size_t j) const {
    return right_walls_.at(i, j) == 1;
  }

  bool hasBottomWall(size_t i, size_t j) const {
    return bottom_walls_.at(i, j) == 1;
  }

  size_t getRows() const { return right_walls_.getRows(); }
  size_t getCols() const { return right_walls_.getCols(); }
};

#endif // MODEL_INCLUDE_MAZE_H_
