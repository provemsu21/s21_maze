#include "../include/maze_generator.h"
#include <cstddef>
#include <map>
#include <random>
#include <vector>

size_t generateIndex(int max_idx) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<size_t> distrib(0, max_idx);
  return distrib(gen);
}

int MazeEllerGenerator::generateChoice() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> distrib(0, 1);
  return distrib(gen);
}

void MazeEllerGenerator::assignSets(size_t dest_row) {
  for (size_t j = 0; j < cols_; ++j) {
    if (bottom_walls_.at(dest_row - 1, j) == 0)
      sets_.at(dest_row, j) = sets_.at(dest_row - 1, j);
    else
      sets_.at(dest_row, j) = ++current_set_number_;
  }
}

void MazeEllerGenerator::mergeSets(size_t row, int old_set, int new_set) {
  for (size_t j = 0; j < cols_; ++j) {
    if (sets_.at(row, j) == old_set) {
      sets_.at(row, j) = new_set;
    }
  }
}

void MazeEllerGenerator::mergeNeighbors(size_t row) {
  for (size_t j = 0; j + 1 < cols_; ++j) {
    int left_set = sets_.at(row, j);
    int right_set = sets_.at(row, j + 1);
    if (left_set != right_set) {
      if (generateChoice()) {
        right_walls_.at(row, j) = 0;
        mergeSets(row, left_set, right_set);
        continue;
      }
    }
    right_walls_.at(row, j) = 1;
  }

  right_walls_.at(row, cols_ - 1) = 1;
}

void MazeEllerGenerator::createDownPass(size_t row) {
  std::map<int, std::vector<size_t>> set_cols;
  for (size_t j = 0; j < cols_; ++j) {
    set_cols[sets_.at(row, j)].push_back(j);
  }

  for (auto &[set, col] : set_cols) {
    bool has_pass = false;

    for (size_t col_idx : col) {
      if (generateChoice()) {
        bottom_walls_.at(row, col_idx) = 1;
      } else {
        has_pass = true;
        bottom_walls_.at(row, col_idx) = 0;
      }
    }

    if (!has_pass) {
      size_t random_vec_idx = generateIndex(col.size() - 1);
      size_t random_col = col[random_vec_idx];
      bottom_walls_.at(row, random_col) = 0;
    }
  }
}

void MazeEllerGenerator::initFirstRow() {
  for (size_t k = 0; k < cols_; ++k) {
    sets_.at(0, k) = ++current_set_number_;
  }
}

void MazeEllerGenerator::initLastRow() {
  if (rows_ == 1) {
    for (size_t j = 0; j + 1 < cols_; ++j) {
      bottom_walls_.at(0, j) = 1;
      int left_set = sets_.at(0, j);
      int right_set = sets_.at(0, j + 1);
      if (left_set != right_set) {
        right_walls_.at(0, j) = 0;
        mergeSets(0, left_set, right_set);
      } else {
        right_walls_.at(0, j) = 1;
      }
    }
    bottom_walls_.at(0, cols_ - 1) = 1;
    right_walls_.at(0, cols_ - 1) = 1;
    return;
  }
  assignSets(rows_ - 1);
  for (size_t j = 0; j + 1 < cols_; ++j) {
    bottom_walls_.at(rows_ - 1, j) = 1;
    int left_set = sets_.at(rows_ - 1, j);
    int right_set = sets_.at(rows_ - 1, j + 1);
    if (left_set != right_set) {
      right_walls_.at(rows_ - 1, j) = 0;
      mergeSets(rows_ - 1, left_set, right_set);
    } else {
      right_walls_.at(rows_ - 1, j) = 1;
    }
  }

  bottom_walls_.at(rows_ - 1, cols_ - 1) = 1;
  right_walls_.at(rows_ - 1, cols_ - 1) = 1;
}

Maze MazeEllerGenerator::generateMaze(size_t i, size_t j) {
  rows_ = i;
  cols_ = j;

  right_walls_ = Matrix<int>(rows_, cols_, 0);
  bottom_walls_ = Matrix<int>(rows_, cols_, 0);
  sets_ = Matrix<int>(rows_, cols_, 0);

  initFirstRow();

  for (size_t k = 0; k + 1 < rows_; ++k) {
    if (k > 0)
      assignSets(k);
    mergeNeighbors(k);
    createDownPass(k);
  }

  initLastRow();

  Maze maze(std::move(right_walls_), std::move(bottom_walls_));

  return maze;
}
