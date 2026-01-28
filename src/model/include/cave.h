#ifndef MODEL_INCLUDE_CAVE_H_
#define MODEL_INCLUDE_CAVE_H_

#include "matrix.h"

class Cave {
private:
  Matrix<int> cave_;

  static constexpr int min_factor_ = 0;
  static constexpr int max_factor_ = 7;

  int aliveFactor_;
  int deathFactor_;

  static constexpr int min_spawn_factor_ = 10;
  static constexpr int max_spawn_factor_ = 90;

  int spawnFactor_;

  bool spawnCell();
  bool isCellAlive(size_t i, size_t j);
  void startCaveInit();

public:
  Cave(size_t rows, size_t cols, int aliveFact, int deathFact, int spawnFact);
  void updateCave();
  Matrix<int> getCave() const { return cave_; }
};

#endif // MODEL_INCLUDE_CAVE_H_
