#include "../include/cave.h"

#include <random>
#include <stdexcept>

void Cave::validate() {
  if (aliveFactor_ < min_factor_ || aliveFactor_ > max_factor_) {
    throw std::invalid_argument("Alive factor must be in range [0, 7]. Got: " +
                                std::to_string(aliveFactor_));
  }

  if (deathFactor_ < min_factor_ || deathFactor_ > max_factor_) {
    throw std::invalid_argument("Death factor must be in range [0, 7]. Got: " +
                                std::to_string(deathFactor_));
  }

  if (spawnFactor_ < min_spawn_factor_ || spawnFactor_ > max_spawn_factor_) {
    throw std::invalid_argument(
        "Spawn factor must be in range [10, 90]. Got: " +
        std::to_string(spawnFactor_));
  }
}

Cave::Cave(size_t rows, size_t cols, int aliveFact, int deathFact,
           int spawnFact)
    : cave_(rows, cols),
      aliveFactor_(aliveFact),
      deathFactor_(deathFact),
      spawnFactor_(spawnFact) {
  validate();
  startCaveInit();
}

Cave::Cave(const Matrix<int> &cave, int aliveFact, int deathFact, int spawnFact)
    : cave_(cave),
      aliveFactor_(aliveFact),
      deathFactor_(deathFact),
      spawnFactor_(spawnFact) {
  validate();
}

Cave::Cave(Matrix<int> &&cave, int aliveFact, int deathFact, int spawnFact)
    : cave_(std::move(cave)),
      aliveFactor_(aliveFact),
      deathFactor_(deathFact),
      spawnFactor_(spawnFact) {
  validate();
}

bool Cave::spawnCell() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> distrib(1, 100);

  int random_value = distrib(gen);

  return random_value <= spawnFactor_;
}

bool Cave::isCellAlive(size_t i, size_t j) { return cave_.at(i, j) == 1; }

void Cave::startCaveInit() {
  for (size_t i = 0; i < cave_.getRows(); ++i) {
    for (size_t j = 0; j < cave_.getCols(); ++j) {
      cave_.at(i, j) = spawnCell() ? 1 : 0;
    }
  }
}

void Cave::updateCave() {
  size_t rows = cave_.getRows();
  size_t cols = cave_.getCols();

  Matrix<int> newCave(rows, cols);

  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols; ++j) {
      bool cellIsAlive = isCellAlive(i, j);
      int aliveNeighbors = 0;

      const int di[] = {-1, -1, -1, 0, 0, 1, 1, 1};
      const int dj[] = {-1, 0, 1, -1, 1, -1, 0, 1};

      for (int k = 0; k < 8; ++k) {
        int ni = static_cast<int>(i) + di[k];
        int nj = static_cast<int>(j) + dj[k];

        if (ni < 0 || ni >= static_cast<int>(rows) || nj < 0 ||
            nj >= static_cast<int>(cols)) {
          aliveNeighbors++;
          continue;
        }

        if (isCellAlive(static_cast<size_t>(ni), static_cast<size_t>(nj))) {
          aliveNeighbors++;
        }
      }

      if (cellIsAlive) {
        if (aliveNeighbors < deathFactor_) {
          newCave.at(i, j) = 0;
        } else {
          newCave.at(i, j) = 1;
        }
      } else {
        if (aliveNeighbors > aliveFactor_) {
          newCave.at(i, j) = 1;
        } else {
          newCave.at(i, j) = 0;
        }
      }
    }
  }

  cave_ = std::move(newCave);
}
