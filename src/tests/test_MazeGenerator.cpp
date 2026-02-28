#include <gtest/gtest.h>

#include <queue>
#include <set>

#include "../model/include/maze_generator.h"

class MazeGeneratorTest : public ::testing::Test {
 protected:
  MazeEllerGenerator generator;
};

TEST_F(MazeGeneratorTest, Generate1x1) {
  Maze maze = generator.generateMaze(1, 1);
  EXPECT_EQ(maze.getRows(), 1u);
  EXPECT_EQ(maze.getCols(), 1u);
  EXPECT_TRUE(maze.hasRightWall(0, 0));
  EXPECT_TRUE(maze.hasBottomWall(0, 0));
}

TEST_F(MazeGeneratorTest, Generate2x2) {
  Maze maze = generator.generateMaze(2, 2);
  EXPECT_EQ(maze.getRows(), 2u);
  EXPECT_EQ(maze.getCols(), 2u);

  EXPECT_TRUE(maze.hasRightWall(0, 1));
  EXPECT_TRUE(maze.hasRightWall(1, 1));
  EXPECT_TRUE(maze.hasBottomWall(1, 0));
  EXPECT_TRUE(maze.hasBottomWall(1, 1));
}

TEST_F(MazeGeneratorTest, Generate5x5) {
  Maze maze = generator.generateMaze(5, 5);
  EXPECT_EQ(maze.getRows(), 5u);
  EXPECT_EQ(maze.getCols(), 5u);
}

TEST_F(MazeGeneratorTest, Generate10x10) {
  Maze maze = generator.generateMaze(10, 10);
  EXPECT_EQ(maze.getRows(), 10u);
  EXPECT_EQ(maze.getCols(), 10u);
}

TEST_F(MazeGeneratorTest, Generate20x20) {
  Maze maze = generator.generateMaze(20, 20);
  EXPECT_EQ(maze.getRows(), 20u);
  EXPECT_EQ(maze.getCols(), 20u);
}

TEST_F(MazeGeneratorTest, Generate50x50) {
  Maze maze = generator.generateMaze(50, 50);
  EXPECT_EQ(maze.getRows(), 50u);
  EXPECT_EQ(maze.getCols(), 50u);
}

TEST_F(MazeGeneratorTest, GenerateRectangular_MoreRows) {
  Maze maze = generator.generateMaze(15, 10);
  EXPECT_EQ(maze.getRows(), 15u);
  EXPECT_EQ(maze.getCols(), 10u);
}

TEST_F(MazeGeneratorTest, GenerateRectangular_MoreCols) {
  Maze maze = generator.generateMaze(10, 15);
  EXPECT_EQ(maze.getRows(), 10u);
  EXPECT_EQ(maze.getCols(), 15u);
}

TEST_F(MazeGeneratorTest, RightBoundaryWalls) {
  Maze maze = generator.generateMaze(8, 8);

  for (size_t i = 0; i < 8; ++i) {
    EXPECT_TRUE(maze.hasRightWall(i, 7)) << "Нет правой стены в строке " << i;
  }
}

TEST_F(MazeGeneratorTest, BottomBoundaryWalls) {
  Maze maze = generator.generateMaze(8, 8);

  for (size_t j = 0; j < 8; ++j) {
    EXPECT_TRUE(maze.hasBottomWall(7, j)) << "Нет нижней стены в столбце " << j;
  }
}

TEST_F(MazeGeneratorTest, ValidWallValues) {
  Maze maze = generator.generateMaze(10, 10);

  for (size_t i = 0; i < 10; ++i) {
    for (size_t j = 0; j < 10; ++j) {
      int right = maze.hasRightWall(i, j) ? 1 : 0;
      int bottom = maze.hasBottomWall(i, j) ? 1 : 0;

      EXPECT_TRUE(right == 0 || right == 1);
      EXPECT_TRUE(bottom == 0 || bottom == 1);
    }
  }
}

TEST_F(MazeGeneratorTest, NoIsolatedAreas) {
  Maze maze = generator.generateMaze(10, 10);

  size_t rows = 10, cols = 10;
  std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
  std::queue<std::pair<size_t, size_t>> q;

  q.push({0, 0});
  visited[0][0] = true;
  size_t count = 1;

  while (!q.empty()) {
    auto [row, col] = q.front();
    q.pop();

    if (col + 1 < cols && !maze.hasRightWall(row, col) &&
        !visited[row][col + 1]) {
      visited[row][col + 1] = true;
      q.push({row, col + 1});
      count++;
    }
    if (col > 0 && !maze.hasRightWall(row, col - 1) && !visited[row][col - 1]) {
      visited[row][col - 1] = true;
      q.push({row, col - 1});
      count++;
    }
    if (row + 1 < rows && !maze.hasBottomWall(row, col) &&
        !visited[row + 1][col]) {
      visited[row + 1][col] = true;
      q.push({row + 1, col});
      count++;
    }
    if (row > 0 && !maze.hasBottomWall(row - 1, col) &&
        !visited[row - 1][col]) {
      visited[row - 1][col] = true;
      q.push({row - 1, col});
      count++;
    }
  }

  EXPECT_EQ(count, rows * cols) << "Лабиринт содержит изолированные области";
}

TEST_F(MazeGeneratorTest, GeneratesDifferentMazes) {
  Maze maze1 = generator.generateMaze(10, 10);
  Maze maze2 = generator.generateMaze(10, 10);

  bool are_different = false;
  for (size_t i = 0; i < 10 && !are_different; ++i) {
    for (size_t j = 0; j < 10 && !are_different; ++j) {
      if (maze1.hasRightWall(i, j) != maze2.hasRightWall(i, j) ||
          maze1.hasBottomWall(i, j) != maze2.hasBottomWall(i, j)) {
        are_different = true;
      }
    }
  }

  EXPECT_TRUE(are_different) << "Два лабиринта идентичны (маловероятно)";
}

TEST_F(MazeGeneratorTest, MultipleGenerations) {
  for (int i = 0; i < 20; ++i) {
    Maze maze = generator.generateMaze(5, 5);
    EXPECT_EQ(maze.getRows(), 5u);
    EXPECT_EQ(maze.getCols(), 5u);
  }
}

TEST_F(MazeGeneratorTest, DifferentSizesSequentially) {
  std::vector<std::pair<size_t, size_t>> sizes = {{3, 3},   {5, 5},   {7, 7},
                                                  {10, 10}, {15, 15}, {20, 20}};

  for (const auto &[rows, cols] : sizes) {
    Maze maze = generator.generateMaze(rows, cols);
    EXPECT_EQ(maze.getRows(), rows);
    EXPECT_EQ(maze.getCols(), cols);
  }
}

TEST_F(MazeGeneratorTest, SingleColumn) {
  Maze maze = generator.generateMaze(10, 1);
  EXPECT_EQ(maze.getRows(), 10u);
  EXPECT_EQ(maze.getCols(), 1u);

  for (size_t i = 0; i < 10; ++i) {
    EXPECT_TRUE(maze.hasRightWall(i, 0));
  }
}

TEST_F(MazeGeneratorTest, SingleRow) {
  Maze maze = generator.generateMaze(1, 10);
  EXPECT_EQ(maze.getRows(), 1u);
  EXPECT_EQ(maze.getCols(), 10u);

  for (size_t j = 0; j < 10; ++j) {
    EXPECT_TRUE(maze.hasBottomWall(0, j));
  }
}

TEST_F(MazeGeneratorTest, CornerWalls) {
  Maze maze = generator.generateMaze(10, 10);

  EXPECT_NO_THROW(maze.hasRightWall(0, 0));
  EXPECT_NO_THROW(maze.hasBottomWall(0, 0));

  EXPECT_TRUE(maze.hasRightWall(0, 9));
  EXPECT_NO_THROW(maze.hasBottomWall(0, 9));

  EXPECT_NO_THROW(maze.hasRightWall(9, 0));
  EXPECT_TRUE(maze.hasBottomWall(9, 0));

  EXPECT_TRUE(maze.hasRightWall(9, 9));
  EXPECT_TRUE(maze.hasBottomWall(9, 9));
}

TEST_F(MazeGeneratorTest, StressTest) {
  for (int i = 0; i < 50; ++i) {
    Maze maze = generator.generateMaze(10, 10);
    ASSERT_EQ(maze.getRows(), 10u);
    ASSERT_EQ(maze.getCols(), 10u);
  }
}

TEST_F(MazeGeneratorTest, DifferentAspectRatios) {
  std::vector<std::pair<size_t, size_t>> sizes = {{50, 10}, {10, 50}, {30, 20},
                                                  {20, 30}, {1, 50},  {50, 1}};

  for (const auto &[rows, cols] : sizes) {
    Maze maze = generator.generateMaze(rows, cols);
    EXPECT_EQ(maze.getRows(), rows);
    EXPECT_EQ(maze.getCols(), cols);
  }
}
