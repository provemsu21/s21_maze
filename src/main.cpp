#include "model/include/matrix.h"
#include "model/include/maze.h"
#include "model/include/maze_loader.h"
#include "model/include/parser.h"
#include <iostream>

int main() {
  std::string filepath = "test_txt_file.txt";
  MazeLoader mazeLoader;
  Maze maze = mazeLoader.loadMazeFromFile(filepath);
  for (size_t i = 0; i < maze.getRightWalls().getRows(); ++i) {
    for (size_t j = 0; j < maze.getRightWalls().getCols(); ++j) {
      std::cout << maze.hasRightWall(i, j) << " ";
    }
    std::cout << "\n";
  }

  for (size_t i = 0; i < maze.getBottomWalls().getRows(); ++i) {
    for (size_t j = 0; j < maze.getBottomWalls().getCols(); ++j) {
      std::cout << maze.hasBottomWall(i, j) << " ";
    }
    std::cout << "\n";
  }
}
