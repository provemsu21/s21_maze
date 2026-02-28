#ifndef MODEL_INCLUDE_MAZE_SERVICES_H_
#define MODEL_INCLUDE_MAZE_SERVICES_H_

#include <fstream>
#include <string>
#include <type_traits>

#include "matrix.h"
#include "maze.h"
#include "parser.h"

class MazeLoader {
 public:
  Maze loadMazeFromFile(const std::string &filepath) {
    MazeParser parser(filepath);
    auto [right_walls_vec, bottom_walls_vec] = parser.parseMazeFile();

    size_t rows = right_walls_vec.size();
    size_t cols = right_walls_vec[0].size();

    Matrix right_walls(std::move(right_walls_vec), rows, cols);
    Matrix bottom_walls(std::move(bottom_walls_vec), rows, cols);

    Maze maze(std::move(right_walls), std::move(bottom_walls));

    return maze;
  }
};

class MazeSaver {
 private:
  void writeMatrix(std::ofstream &os, const Matrix<int> &matrix) {
    size_t rows = matrix.getRows();
    size_t cols = matrix.getCols();
    for (size_t i = 0; i < rows; ++i) {
      for (size_t j = 0; j < cols; ++j) {
        os << matrix.at(i, j);
        if (j != cols - 1) {
          os << " ";
        }
      }
      os << "\n";
    }
  }

 public:
  void saveMazeToFile(const Maze &maze, const std::string &filepath) {
    std::ofstream os(filepath, std::ios::out);
    if (!os.is_open()) {
      throw std::runtime_error("Cannot open file " + filepath);
    }

    size_t rows = maze.getRows();
    size_t cols = maze.getCols();

    os << rows << " " << cols << "\n";

    writeMatrix(os, maze.getRightWalls());
    os << "\n";
    writeMatrix(os, maze.getBottomWalls());

    os.close();
  }
};

#endif  // MODEL_INCLUDE_MAZE_SERVICES_H_
