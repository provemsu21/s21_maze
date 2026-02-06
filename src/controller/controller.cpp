#include "controller.h"
#include "../model/include/cave_services.h"
#include "../model/include/maze_generator.h"
#include "../model/include/maze_services.h"
#include "../model/include/maze_solver.h"

void Controller::calculateMazeRenderParams() {
  if (!maze_.has_value())
    return;
  maze_render_params_.cellWidth = MAZE_WINDOW_WIDTH / maze_.value().getCols();
  maze_render_params_.cellHeight = MAZE_WINDOW_HEIGHT / maze_.value().getRows();
  maze_render_params_.windowWidth = MAZE_WINDOW_WIDTH;
  maze_render_params_.windowHeight = MAZE_WINDOW_HEIGHT;
  maze_render_params_.wallThickness = MAZE_WALL_THICKNESS;
  maze_render_params_.solutionLineWidth = MAZE_SOLUTION_LINE_WIDTH;
}

void Controller::loadMazeFromFile(const std::string &filepath) {
  MazeLoader loader;
  maze_ = loader.loadMazeFromFile(filepath);
  currentPath_.clear();
  calculateMazeRenderParams();
}

void Controller::saveMazeToFile(const std::string &filepath) {
  if (!maze_.has_value())
    return;
  MazeSaver saver;
  saver.saveMazeToFile(maze_.value(), filepath);
}

void Controller::generateMaze(size_t i, size_t j) {
  MazeEllerGenerator generator;
  maze_ = generator.generateMaze(i, j);
  currentPath_.clear();
  calculateMazeRenderParams();
}

void Controller::solveMaze(const Point &start, const Point &end) {
  if (!maze_.has_value())
    return;
  MazeSolver solver(maze_.value());
  Path path = solver.solveMaze(start, end);
  currentPath_ = path;
}

void Controller::calculateCaveRenderParams() {
  if (!cave_.has_value())
    return;
  cave_render_params_.cellWidth = CAVE_WINDOW_WIDTH / cave_.value().getCols();
  cave_render_params_.cellHeight = CAVE_WINDOW_HEIGHT / cave_.value().getRows();
  cave_render_params_.windowWidth = CAVE_WINDOW_WIDTH;
  cave_render_params_.windowHeight = CAVE_WINDOW_HEIGHT;
  cave_render_params_.wallThickness = CAVE_WALL_THICKNESS;
  cave_render_params_.solutionLineWidth = CAVE_SOLUTION_LINE_WIDTH;
}

void Controller::loadCaveFromFile(const std::string &filepath) {
  CaveLoader loader;
  cave_ = loader.loadCaveFromFile(filepath);
  calculateCaveRenderParams();
}

void Controller::saveCaveToFile(const std::string &filepath) {
  if (!cave_.has_value())
    return;
  CaveSaver saver;
  saver.saveCaveToFile(cave_.value(), filepath);
}

void Controller::generateCave(size_t i, size_t j, int aliveFact, int deathFact,
                              int spawnFact) {
  cave_.emplace(i, j, aliveFact, deathFact, spawnFact);
  calculateCaveRenderParams();
}

void Controller::updateCave() {
  if (!cave_.has_value())
    return;
  cave_.value().updateCave();
}
