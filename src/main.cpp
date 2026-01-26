#include "model/include/matrix.h"
#include "model/include/maze.h"
#include "model/include/maze_generator.h"
#include "model/include/maze_services.h"
#include <iostream>

void printMaze(const Maze &maze) {
  for (size_t i = 0; i < maze.getRightWalls().getRows(); ++i) {
    for (size_t j = 0; j < maze.getRightWalls().getCols(); ++j) {
      std::cout << maze.hasRightWall(i, j) << " ";
    }
    std::cout << "\n";
  }
  std::cout << "\n";
  for (size_t i = 0; i < maze.getBottomWalls().getRows(); ++i) {
    for (size_t j = 0; j < maze.getBottomWalls().getCols(); ++j) {
      std::cout << maze.hasBottomWall(i, j) << " ";
    }
    std::cout << "\n";
  }
  std::cout << "\n";
}

int main() {
  std::string filepath = "test_txt_file.txt";
  MazeEllerGenerator mazeGenerator;
  Maze maze_before_save = mazeGenerator.generateMaze(50, 50);
  printMaze(maze_before_save);
  MazeSaver mazeSaver;
  mazeSaver.saveMazeToFile(maze_before_save, filepath);
  MazeLoader mazeLoader;
  Maze maze = mazeLoader.loadMazeFromFile(filepath);
  printMaze(maze_before_save);
}
