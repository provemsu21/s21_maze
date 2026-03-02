#include "../include/maze_solver.h"

#include <algorithm>
#include <queue>

bool MazeSolver::isValidMove(size_t from_row, size_t from_col, size_t to_row,
                             size_t to_col) const {
  if (to_col == from_col + 1 && to_row == from_row) {  // right
    return !maze_.hasRightWall(from_row, from_col);
  }

  if (to_col + 1 == from_col && to_row == from_row) {  // left
    return !maze_.hasRightWall(to_row, to_col);
  }

  if (to_row == from_row + 1 && to_col == from_col) {  // down
    return !maze_.hasBottomWall(from_row, from_col);
  }

  if (to_row + 1 == from_row && to_col == from_col) {  // up
    return !maze_.hasBottomWall(to_row, to_col);
  }

  return false;
}

Path MazeSolver::reconstructPath(const Matrix<Point> &parent,
                                 const Point &start, const Point &end) const {
  Path path;
  Point current = end;

  while (current != start) {
    path.push_back(current);
    current = parent.at(current.i, current.j);
  }
  path.push_back(start);

  std::reverse(path.begin(), path.end());
  return path;
}

Path MazeSolver::solveMaze(const Point &start, const Point &end) const {
  size_t rows = maze_.getRows();
  size_t cols = maze_.getCols();

  if (start.i >= rows || start.j >= cols || end.i >= rows || end.j >= cols) {
    return Path();
  }

  std::queue<Point> cells;
  Matrix<Point> parent(rows, cols);
  Matrix<char> visited(rows, cols, 0);

  cells.push(start);
  parent.at(start.i, start.j) = start;
  visited.at(start.i, start.j) = true;

  const int row_direction[] = {1, -1, 0, 0};
  const int col_direction[] = {0, 0, 1, -1};

  while (!cells.empty()) {
    Point current = cells.front();
    cells.pop();

    if (current == end) {
      return reconstructPath(parent, start, end);
    }

    for (int k = 0; k < 4; ++k) {  // WASD
      int new_row = static_cast<int>(current.i) + row_direction[k];
      int new_col = static_cast<int>(current.j) + col_direction[k];

      if (new_row < 0 || new_row >= static_cast<int>(rows) || new_col < 0 ||
          new_col >= static_cast<int>(cols)) {
        continue;
      }

      size_t next_row = static_cast<size_t>(new_row);
      size_t next_col = static_cast<size_t>(new_col);

      if (visited.at(next_row, next_col) == 0 &&
          isValidMove(current.i, current.j, next_row, next_col)) {
        visited.at(next_row, next_col) = 1;
        parent.at(next_row, next_col) = current;
        cells.push({next_row, next_col});
      }
    }
  }
  return Path();
}
