#ifndef MODEL_INCLUDE_CAVE_H_
#define MODEL_INCLUDE_CAVE_H_

#include "matrix.h"

/// @brief Клеточный автомат для генерации пещер (аналог игры «Жизнь»).
/// @details Ячейка = 1 (живая/стена), 0 (мёртвая/проход).
///          Правила обновления учитывают 8 соседей; выход за границу
///          считается живым соседом.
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

  void validate();

  bool spawnCell();
  bool isCellAlive(size_t i, size_t j);
  void startCaveInit();

 public:
  Cave(size_t rows, size_t cols, int aliveFact, int deathFact, int spawnFact);
  Cave(const Matrix<int> &cave, int aliveFact, int deathFact, int spawnFact);
  Cave(Matrix<int> &&cave, int aliveFact, int deathFact, int spawnFact);
  void updateCave();

  Matrix<int> getCave() const { return cave_; }
  int getAliveFactor() const { return aliveFactor_; }
  int getDeathFactor() const { return deathFactor_; }
  int getSpawnFactor() const { return spawnFactor_; }
  size_t getRows() const { return cave_.getRows(); }
  size_t getCols() const { return cave_.getCols(); }
};

#endif  // MODEL_INCLUDE_CAVE_H_
