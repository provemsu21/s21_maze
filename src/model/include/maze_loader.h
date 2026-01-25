#ifndef MODEL_INCLUDE_MAZE_SERVICES_H_
#define MODEL_INCLUDE_MAZE_SERVICES_H_

#include "matrix.h"
#include "maze.h"
#include "parser.h"
#include <string>

class MazeLoader {
public:
  Maze loadMazeFromFile(const std::string &filepath) {
    Parser parser(filepath);
    auto [right_walls_vec, bottom_walls_vec] = parser.parseMazeFile();

    size_t rows = right_walls_vec.size();
    size_t cols = right_walls_vec[0].size();

    Matrix right_walls(std::move(right_walls_vec), rows, cols);
    Matrix bottom_walls(std::move(bottom_walls_vec), rows, cols);

    Maze maze(std::move(right_walls), std::move(bottom_walls));

    return maze;
  }
};

#endif // MODEL_INCLUDE_MAZE_SERVICES_H_
