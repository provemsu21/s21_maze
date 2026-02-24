#include "../model/include/cave.h"
#include "../model/include/matrix.h"
#include <gtest/gtest.h>

static void ExpectOnlyBinaryValues(const Cave &cave) {
  for (size_t i = 0; i < cave.getRows(); ++i) {
    for (size_t j = 0; j < cave.getCols(); ++j) {
      int v = cave.getCave().at(i, j);
      EXPECT_TRUE(v == 0 || v == 1)
          << "Недопустимое значение клетки (" << i << "," << j << "): " << v;
    }
  }
}

static Matrix<int> MakeMatrix(size_t rows, size_t cols, int val) {
  std::vector<std::vector<int>> data(rows, std::vector<int>(cols, val));
  return Matrix<int>(std::move(data), rows, cols);
}

class CaveTest : public ::testing::Test {};

TEST_F(CaveTest, ConstructorSizeRows) {
  Cave cave(5, 3, 3, 4, 50);
  EXPECT_EQ(cave.getRows(), 5u);
}

TEST_F(CaveTest, ConstructorSizeCols) {
  Cave cave(5, 3, 3, 4, 50);
  EXPECT_EQ(cave.getCols(), 3u);
}

TEST_F(CaveTest, ConstructorGetters) {
  Cave cave(4, 4, 2, 5, 60);
  EXPECT_EQ(cave.getAliveFactor(), 2);
  EXPECT_EQ(cave.getDeathFactor(), 5);
  EXPECT_EQ(cave.getSpawnFactor(), 60);
}

TEST_F(CaveTest, ConstructorMinValidParams) {
  EXPECT_NO_THROW(Cave(1, 1, 0, 0, 10));
}

TEST_F(CaveTest, ConstructorMaxValidParams) {
  EXPECT_NO_THROW(Cave(50, 50, 7, 7, 90));
}

TEST_F(CaveTest, ConstructorCellsAreBinary) {
  Cave cave(10, 10, 3, 4, 50);
  ExpectOnlyBinaryValues(cave);
}

TEST_F(CaveTest, ConstructorSize1x1) {
  Cave cave(1, 1, 3, 4, 50);
  EXPECT_EQ(cave.getRows(), 1u);
  EXPECT_EQ(cave.getCols(), 1u);
  ExpectOnlyBinaryValues(cave);
}

TEST_F(CaveTest, ConstructorSize50x50) {
  Cave cave(50, 50, 3, 4, 50);
  EXPECT_EQ(cave.getRows(), 50u);
  EXPECT_EQ(cave.getCols(), 50u);
  ExpectOnlyBinaryValues(cave);
}

TEST_F(CaveTest, ConstructorRectangularMoreRows) {
  Cave cave(30, 10, 3, 4, 50);
  EXPECT_EQ(cave.getRows(), 30u);
  EXPECT_EQ(cave.getCols(), 10u);
}

TEST_F(CaveTest, ConstructorRectangularMoreCols) {
  Cave cave(10, 30, 3, 4, 50);
  EXPECT_EQ(cave.getRows(), 10u);
  EXPECT_EQ(cave.getCols(), 30u);
}

TEST_F(CaveTest, ValidationAliveFactorNegative) {
  EXPECT_THROW(Cave(5, 5, -1, 4, 50), std::invalid_argument);
}

TEST_F(CaveTest, ValidationAliveFactorTooLarge) {
  EXPECT_THROW(Cave(5, 5, 8, 4, 50), std::invalid_argument);
}

TEST_F(CaveTest, ValidationAliveFactorMinBoundary) {
  EXPECT_NO_THROW(Cave(5, 5, 0, 4, 50));
}

TEST_F(CaveTest, ValidationAliveFactorMaxBoundary) {
  EXPECT_NO_THROW(Cave(5, 5, 7, 4, 50));
}

TEST_F(CaveTest, ValidationDeathFactorNegative) {
  EXPECT_THROW(Cave(5, 5, 3, -1, 50), std::invalid_argument);
}

TEST_F(CaveTest, ValidationDeathFactorTooLarge) {
  EXPECT_THROW(Cave(5, 5, 3, 8, 50), std::invalid_argument);
}

TEST_F(CaveTest, ValidationDeathFactorMinBoundary) {
  EXPECT_NO_THROW(Cave(5, 5, 3, 0, 50));
}

TEST_F(CaveTest, ValidationDeathFactorMaxBoundary) {
  EXPECT_NO_THROW(Cave(5, 5, 3, 7, 50));
}

TEST_F(CaveTest, ValidationSpawnFactorTooSmall) {
  EXPECT_THROW(Cave(5, 5, 3, 4, 9), std::invalid_argument);
}

TEST_F(CaveTest, ValidationSpawnFactorTooLarge) {
  EXPECT_THROW(Cave(5, 5, 3, 4, 91), std::invalid_argument);
}

TEST_F(CaveTest, ValidationSpawnFactorMinBoundary) {
  EXPECT_NO_THROW(Cave(5, 5, 3, 4, 10));
}

TEST_F(CaveTest, ValidationSpawnFactorMaxBoundary) {
  EXPECT_NO_THROW(Cave(5, 5, 3, 4, 90));
}

TEST_F(CaveTest, ValidationSpawnFactorZero) {
  EXPECT_THROW(Cave(5, 5, 3, 4, 0), std::invalid_argument);
}

TEST_F(CaveTest, ConstructorFromConstMatrix_Size) {
  Matrix<int> m = MakeMatrix(4, 6, 0);
  Cave cave(m, 3, 4, 50);
  EXPECT_EQ(cave.getRows(), 4u);
  EXPECT_EQ(cave.getCols(), 6u);
}

TEST_F(CaveTest, ConstructorFromConstMatrix_Getters) {
  Matrix<int> m = MakeMatrix(4, 4, 0);
  Cave cave(m, 1, 6, 70);
  EXPECT_EQ(cave.getAliveFactor(), 1);
  EXPECT_EQ(cave.getDeathFactor(), 6);
  EXPECT_EQ(cave.getSpawnFactor(), 70);
}

TEST_F(CaveTest, ConstructorFromConstMatrix_DataPreserved) {
  Matrix<int> m = MakeMatrix(3, 3, 1);
  Cave cave(m, 3, 4, 50);
  for (size_t i = 0; i < 3; ++i)
    for (size_t j = 0; j < 3; ++j)
      EXPECT_EQ(cave.getCave().at(i, j), 1);
}

TEST_F(CaveTest, ConstructorFromConstMatrix_InvalidAliveFactor) {
  Matrix<int> m = MakeMatrix(3, 3, 0);
  EXPECT_THROW(Cave(m, -1, 4, 50), std::invalid_argument);
}

TEST_F(CaveTest, ConstructorFromConstMatrix_InvalidDeathFactor) {
  Matrix<int> m = MakeMatrix(3, 3, 0);
  EXPECT_THROW(Cave(m, 3, 8, 50), std::invalid_argument);
}

TEST_F(CaveTest, ConstructorFromConstMatrix_InvalidSpawnFactor) {
  Matrix<int> m = MakeMatrix(3, 3, 0);
  EXPECT_THROW(Cave(m, 3, 4, 5), std::invalid_argument);
}

TEST_F(CaveTest, ConstructorFromMoveMatrix_Size) {
  Matrix<int> m = MakeMatrix(7, 5, 0);
  Cave cave(std::move(m), 3, 4, 50);
  EXPECT_EQ(cave.getRows(), 7u);
  EXPECT_EQ(cave.getCols(), 5u);
}

TEST_F(CaveTest, ConstructorFromMoveMatrix_Getters) {
  Matrix<int> m = MakeMatrix(3, 3, 0);
  Cave cave(std::move(m), 2, 5, 80);
  EXPECT_EQ(cave.getAliveFactor(), 2);
  EXPECT_EQ(cave.getDeathFactor(), 5);
  EXPECT_EQ(cave.getSpawnFactor(), 80);
}

TEST_F(CaveTest, ConstructorFromMoveMatrix_DataPreserved) {
  Matrix<int> m = MakeMatrix(3, 3, 1);
  Cave cave(std::move(m), 3, 4, 50);
  for (size_t i = 0; i < 3; ++i)
    for (size_t j = 0; j < 3; ++j)
      EXPECT_EQ(cave.getCave().at(i, j), 1);
}

TEST_F(CaveTest, ConstructorFromMoveMatrix_InvalidAliveFactor) {
  Matrix<int> m = MakeMatrix(3, 3, 0);
  EXPECT_THROW(Cave(std::move(m), 9, 4, 50), std::invalid_argument);
}

TEST_F(CaveTest, ConstructorFromMoveMatrix_InvalidDeathFactor) {
  Matrix<int> m = MakeMatrix(3, 3, 0);
  EXPECT_THROW(Cave(std::move(m), 3, -2, 50), std::invalid_argument);
}

TEST_F(CaveTest, ConstructorFromMoveMatrix_InvalidSpawnFactor) {
  Matrix<int> m = MakeMatrix(3, 3, 0);
  EXPECT_THROW(Cave(std::move(m), 3, 4, 100), std::invalid_argument);
}

TEST_F(CaveTest, SpawnFactor10ProducesFewerAliveCells) {
  int alive_count = 0;
  const int total = 1000;
  for (int trial = 0; trial < 10; ++trial) {
    Cave cave(10, 10, 3, 4, 10);
    for (size_t i = 0; i < cave.getRows(); ++i)
      for (size_t j = 0; j < cave.getCols(); ++j)
        alive_count += cave.getCave().at(i, j);
  }
  EXPECT_LT(alive_count, total / 2)
      << "При spawnFactor=10 живых клеток должно быть меньше половины";
}

TEST_F(CaveTest, SpawnFactor90ProducesMoreAliveCells) {
  int alive_count = 0;
  const int total = 1000;
  for (int trial = 0; trial < 10; ++trial) {
    Cave cave(10, 10, 3, 4, 90);
    for (size_t i = 0; i < cave.getRows(); ++i)
      for (size_t j = 0; j < cave.getCols(); ++j)
        alive_count += cave.getCave().at(i, j);
  }
  EXPECT_GT(alive_count, total / 2)
      << "При spawnFactor=90 живых клеток должно быть больше половины";
}

TEST_F(CaveTest, UpdateCave_SizeUnchanged) {
  Cave cave(8, 8, 3, 4, 50);
  cave.updateCave();
  EXPECT_EQ(cave.getRows(), 8u);
  EXPECT_EQ(cave.getCols(), 8u);
}

TEST_F(CaveTest, UpdateCave_CellsRemainBinary) {
  Cave cave(10, 10, 3, 4, 50);
  cave.updateCave();
  ExpectOnlyBinaryValues(cave);
}

TEST_F(CaveTest, UpdateCave_MultipleCallsDoNotCrash) {
  Cave cave(10, 10, 3, 4, 50);
  for (int i = 0; i < 20; ++i) {
    EXPECT_NO_THROW(cave.updateCave());
  }
}

TEST_F(CaveTest, UpdateCave_MultipleCallsSizeStable) {
  Cave cave(15, 15, 3, 4, 50);
  for (int i = 0; i < 10; ++i) {
    cave.updateCave();
    EXPECT_EQ(cave.getRows(), 15u);
    EXPECT_EQ(cave.getCols(), 15u);
  }
}

TEST_F(CaveTest, UpdateCave_MultipleCallsCellsBinary) {
  Cave cave(10, 10, 3, 4, 50);
  for (int i = 0; i < 10; ++i) {
    cave.updateCave();
    ExpectOnlyBinaryValues(cave);
  }
}

TEST_F(CaveTest, UpdateCave_AllAlive_HighDeathFactor_StaysAlive) {
  Matrix<int> m = MakeMatrix(5, 5, 1);
  Cave cave(m, 3, 4, 50);
  cave.updateCave();
  for (size_t i = 0; i < 5; ++i)
    for (size_t j = 0; j < 5; ++j)
      EXPECT_EQ(cave.getCave().at(i, j), 1)
          << "Клетка (" << i << "," << j << ") должна остаться живой";
}

TEST_F(CaveTest, UpdateCave_AllDead_CornersRevive) {
  Matrix<int> m = MakeMatrix(5, 5, 0);
  Cave cave(m, 3, 4, 50);
  cave.updateCave();
  EXPECT_EQ(cave.getCave().at(0, 0), 1) << "Угол (0,0) должен ожить";
  EXPECT_EQ(cave.getCave().at(0, 4), 1) << "Угол (0,4) должен ожить";
  EXPECT_EQ(cave.getCave().at(4, 0), 1) << "Угол (4,0) должен ожить";
  EXPECT_EQ(cave.getCave().at(4, 4), 1) << "Угол (4,4) должен ожить";
}

TEST_F(CaveTest, UpdateCave_AllDead_MaxAliveFactor_NothingRevives) {
  Matrix<int> m = MakeMatrix(5, 5, 0);
  Cave cave(m, 7, 4, 50);
  cave.updateCave();
  for (size_t i = 0; i < 5; ++i)
    for (size_t j = 0; j < 5; ++j)
      EXPECT_EQ(cave.getCave().at(i, j), 0)
          << "Клетка (" << i << "," << j
          << ") не должна ожить при aliveFactor=7";
}

TEST_F(CaveTest, UpdateCave_AllAlive_ZeroDeathFactor_NeverDies) {
  Matrix<int> m = MakeMatrix(5, 5, 1);
  Cave cave(m, 3, 0, 50);
  cave.updateCave();
  for (size_t i = 0; i < 5; ++i)
    for (size_t j = 0; j < 5; ++j)
      EXPECT_EQ(cave.getCave().at(i, j), 1)
          << "Клетка (" << i << "," << j
          << ") должна остаться живой при deathFactor=0";
}

TEST_F(CaveTest, UpdateCave_AllAlive_DeathFactor7_NoDeath) {
  Matrix<int> m = MakeMatrix(5, 5, 1);
  Cave cave(m, 3, 7, 50);
  cave.updateCave();
  for (size_t i = 0; i < 5; ++i)
    for (size_t j = 0; j < 5; ++j)
      EXPECT_EQ(cave.getCave().at(i, j), 1)
          << "Клетка (" << i << "," << j << ") не должна умереть";
}

TEST_F(CaveTest, UpdateCave_StableState_AllOnes_ZeroDeathFactor) {
  Matrix<int> m = MakeMatrix(6, 6, 1);
  Cave cave(m, 3, 0, 50);
  for (int step = 0; step < 50; ++step)
    cave.updateCave();
  for (size_t i = 0; i < 6; ++i)
    for (size_t j = 0; j < 6; ++j)
      EXPECT_EQ(cave.getCave().at(i, j), 1);
}

TEST_F(CaveTest, UpdateCave_1x1_AliveCell_StaysAlive) {
  std::vector<std::vector<int>> data = {{1}};
  Matrix<int> m(std::move(data), 1, 1);
  Cave cave(m, 3, 4, 50);
  cave.updateCave();
  EXPECT_EQ(cave.getCave().at(0, 0), 1);
}

TEST_F(CaveTest, UpdateCave_1x1_DeadCell_Revives) {
  std::vector<std::vector<int>> data = {{0}};
  Matrix<int> m(std::move(data), 1, 1);
  Cave cave(m, 3, 4, 50);
  cave.updateCave();
  EXPECT_EQ(cave.getCave().at(0, 0), 1);
}

TEST_F(CaveTest, UpdateCave_1x1_DeadCell_MaxAliveFactor_Revives) {
  std::vector<std::vector<int>> data = {{0}};
  Matrix<int> m(std::move(data), 1, 1);
  Cave cave(m, 7, 4, 50);
  cave.updateCave();
  EXPECT_EQ(cave.getCave().at(0, 0), 1);
}

TEST_F(CaveTest, GetCave_ReturnsCurrentState) {
  Matrix<int> m = MakeMatrix(3, 3, 1);
  Cave cave(m, 3, 4, 50);
  Matrix<int> before = cave.getCave();
  cave.updateCave();
  Matrix<int> after = cave.getCave();

  EXPECT_EQ(before.getRows(), after.getRows());
  EXPECT_EQ(before.getCols(), after.getCols());
}

TEST_F(CaveTest, GetCave_ReturnsCopy) {
  Matrix<int> m = MakeMatrix(3, 3, 0);
  Cave cave(m, 3, 4, 50);
  Matrix<int> copy1 = cave.getCave();
  Matrix<int> copy2 = cave.getCave();
  for (size_t i = 0; i < 3; ++i)
    for (size_t j = 0; j < 3; ++j)
      EXPECT_EQ(copy1.at(i, j), copy2.at(i, j));
}

TEST_F(CaveTest, StressTest_ManyUpdates_50x50) {
  Cave cave(50, 50, 3, 4, 50);
  for (int i = 0; i < 100; ++i) {
    EXPECT_NO_THROW(cave.updateCave());
  }
  EXPECT_EQ(cave.getRows(), 50u);
  EXPECT_EQ(cave.getCols(), 50u);
  ExpectOnlyBinaryValues(cave);
}

TEST_F(CaveTest, StressTest_ManyConstructions) {
  for (int i = 0; i < 50; ++i) {
    Cave cave(10, 10, 3, 4, 50);
    ExpectOnlyBinaryValues(cave);
  }
}

TEST_F(CaveTest, UpdateCave_1xN) {
  Cave cave(1, 50, 3, 4, 50);
  cave.updateCave();
  EXPECT_EQ(cave.getRows(), 1u);
  EXPECT_EQ(cave.getCols(), 50u);
  ExpectOnlyBinaryValues(cave);
}

TEST_F(CaveTest, UpdateCave_Nx1) {
  Cave cave(50, 1, 3, 4, 50);
  cave.updateCave();
  EXPECT_EQ(cave.getRows(), 50u);
  EXPECT_EQ(cave.getCols(), 1u);
  ExpectOnlyBinaryValues(cave);
}

TEST_F(CaveTest, DifferentGenerationsAreRandom) {
  bool found_difference = false;
  for (int trial = 0; trial < 30 && !found_difference; ++trial) {
    Cave cave1(10, 10, 3, 4, 50);
    Cave cave2(10, 10, 3, 4, 50);
    for (size_t i = 0; i < 10 && !found_difference; ++i)
      for (size_t j = 0; j < 10 && !found_difference; ++j)
        if (cave1.getCave().at(i, j) != cave2.getCave().at(i, j))
          found_difference = true;
  }
  EXPECT_TRUE(found_difference);
}

TEST_F(CaveTest, AllGettersAreCalled) {
  Cave cave(5, 5, 2, 5, 60);
  EXPECT_EQ(cave.getAliveFactor(), 2);
  EXPECT_EQ(cave.getDeathFactor(), 5);
  EXPECT_EQ(cave.getSpawnFactor(), 60);
  EXPECT_EQ(cave.getRows(), 5u);
  EXPECT_EQ(cave.getCols(), 5u);
  EXPECT_NO_THROW(cave.getCave());
}
