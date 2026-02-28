#ifndef MODEL_INCLUDE_MAZE_H_
#define MODEL_INCLUDE_MAZE_H_

#include "matrix.h"

/// @brief Структура данных лабиринта: хранит правые и нижние стены ячеек.
/// @details Стена закодирована как 1, отсутствие — 0.
///          Внешние границы всегда имеют стены.
class Maze {
 private:
  Matrix<int> right_walls_;
  Matrix<int> bottom_walls_;

 public:
  Maze(const Matrix<int> &r_walls, const Matrix<int> &b_walls)
      : right_walls_(r_walls), bottom_walls_(b_walls) {}

  Maze(Matrix<int> &&r_walls, Matrix<int> &&b_walls)
      : right_walls_(std::move(r_walls)), bottom_walls_(std::move(b_walls)) {}

  Maze(size_t rows, size_t cols)
      : right_walls_(rows, cols), bottom_walls_(rows, cols) {}

  const Matrix<int> &getRightWalls() const { return right_walls_; }
  const Matrix<int> &getBottomWalls() const { return bottom_walls_; }

  bool hasRightWall(size_t i, size_t j) const {
    return right_walls_.at(i, j) == 1;
  }

  bool hasBottomWall(size_t i, size_t j) const {
    return bottom_walls_.at(i, j) == 1;
  }

  size_t getRows() const { return right_walls_.getRows(); }
  size_t getCols() const { return right_walls_.getCols(); }
};

#endif  // MODEL_INCLUDE_MAZE_H_
