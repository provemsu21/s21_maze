#include "controller.h"
#include "../model/include/cave.h"
#include "../model/include/maze.h"
#include "../model/include/model.h"
#include <memory>

Controller::Controller(Model *model) : model_(model) {}

void Controller::loadMazeFromFile(const std::string &filepath) {
  model_->loadMazeFromFile(filepath);
  calculateMazeRenderParams();
}
void Controller::saveMazeToFile(const std::string &filepath) {
  model_->saveMazeToFile(filepath);
}
void Controller::generateMaze(size_t i, size_t j) {
  model_->generateMaze(i, j);
  calculateMazeRenderParams();
}
void Controller::solveMaze(const Point &start, const Point &end) {
  model_->solveMaze(start, end);
}

void Controller::calculateMazeRenderParams() {
  if (!model_->hasMaze())
    return;
  maze_render_params_.cellWidth =
      MAZE_WINDOW_WIDTH / model_->getMaze()->getCols();
  maze_render_params_.cellHeight =
      MAZE_WINDOW_HEIGHT / model_->getMaze()->getRows();
  maze_render_params_.windowWidth = MAZE_WINDOW_WIDTH;
  maze_render_params_.windowHeight = MAZE_WINDOW_HEIGHT;
  maze_render_params_.wallThickness = MAZE_WALL_THICKNESS;
  maze_render_params_.solutionLineWidth = MAZE_SOLUTION_LINE_WIDTH;
}

void Controller::calculateCaveRenderParams() {
  if (!model_->hasCave())
    return;
  cave_render_params_.cellWidth =
      CAVE_WINDOW_WIDTH / model_->getCave()->getCols();
  cave_render_params_.cellHeight =
      CAVE_WINDOW_HEIGHT / model_->getCave()->getRows();
  cave_render_params_.windowWidth = CAVE_WINDOW_WIDTH;
  cave_render_params_.windowHeight = CAVE_WINDOW_HEIGHT;
  cave_render_params_.wallThickness = CAVE_WALL_THICKNESS;
  cave_render_params_.solutionLineWidth = CAVE_SOLUTION_LINE_WIDTH;
}

void Controller::loadCaveFromFile(const std::string &filepath) {
  model_->loadCaveFromFile(filepath);
  calculateCaveRenderParams();
}

void Controller::saveCaveToFile(const std::string &filepath) {
  model_->saveCaveToFile(filepath);
}

void Controller::generateCave(size_t i, size_t j, int aliveFact, int deathFact,
                              int spawnFact) {
  model_->generateCave(i, j, aliveFact, deathFact, spawnFact);
  calculateCaveRenderParams();
}

void Controller::updateCave() { model_->updateCave(); }

const Path &Controller::getSolutionPath() { return model_->getSolutionPath(); }

bool Controller::hasMaze() const { return model_->hasMaze(); }
bool Controller::hasCave() const { return model_->hasCave(); }

const Maze *Controller::getMaze() const { return model_->getMaze(); }
const Cave *Controller::getCave() const { return model_->getCave(); }
