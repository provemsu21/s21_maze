#include "../include/model.h"
#include "../include/cave.h"
#include "../include/cave_services.h"
#include "../include/maze.h"
#include "../include/maze_generator.h"
#include "../include/maze_services.h"
#include "../include/maze_solver.h"
#include "../include/point.h"
#include <memory>

void Model::loadMazeFromFile(const std::string &filepath) {
  MazeLoader loader;
  maze_ = std::make_unique<Maze>(loader.loadMazeFromFile(filepath));
  resetSolutionPath();
}

void Model::saveMazeToFile(const std::string &filepath) {
  if (maze_.get() == nullptr)
    return;
  MazeSaver saver;
  saver.saveMazeToFile(*maze_.get(), filepath);
}

void Model::generateMaze(size_t i, size_t j) {
  MazeEllerGenerator generator;
  maze_ = std::make_unique<Maze>(generator.generateMaze(i, j));
  resetSolutionPath();
}

void Model::solveMaze(const Point &start, const Point &end) {
  if (maze_.get() == nullptr)
    return;
  MazeSolver solver(*maze_.get());
  Path path = solver.solveMaze(start, end);
  curSolutionPath_ = path;
}

void Model::loadCaveFromFile(const std::string &filepath) {
  CaveLoader loader;
  cave_ = std::make_unique<Cave>(loader.loadCaveFromFile(filepath));
}

void Model::saveCaveToFile(const std::string &filepath) {
  if (cave_.get() == nullptr)
    return;
  CaveSaver saver;
  saver.saveCaveToFile(*cave_.get(), filepath);
}

void Model::generateCave(size_t i, size_t j, int aliveFact, int deathFact,
                         int spawnFact) {
  Cave new_cave(i, j, aliveFact, deathFact, spawnFact);
  cave_ = std::make_unique<Cave>(new_cave);
}

void Model::updateCave() {
  if (cave_.get() == nullptr)
    return;
  cave_->updateCave();
}

void Model::resetSolutionPath() { curSolutionPath_.clear(); }

Model::~Model() = default;
