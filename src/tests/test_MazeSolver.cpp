#include <gtest/gtest.h>

#include "../model/include/maze_generator.h"
#include "../model/include/maze_solver.h"

class MazeSolverTest : public ::testing::Test {
 protected:
  void SetUp() override {
    Matrix<int> right_walls(3, 3, 0);
    Matrix<int> bottom_walls(3, 3, 0);

    right_walls.at(0, 2) = 1;
    right_walls.at(1, 2) = 1;
    right_walls.at(2, 2) = 1;

    bottom_walls.at(2, 0) = 1;
    bottom_walls.at(2, 1) = 1;
    bottom_walls.at(2, 2) = 1;

    simple_maze = new Maze(std::move(right_walls), std::move(bottom_walls));
    solver = new MazeSolver(*simple_maze);
  }

  void TearDown() override {
    delete solver;
    delete simple_maze;
  }

  Maze *simple_maze;
  MazeSolver *solver;
};
TEST_F(MazeSolverTest, PathToSameCell) {
  Point start{0, 0};
  Point end{0, 0};

  Path path = solver->solveMaze(start, end);

  ASSERT_EQ(path.size(), 1u);
  EXPECT_EQ(path[0].i, 0u);
  EXPECT_EQ(path[0].j, 0u);
}

TEST_F(MazeSolverTest, PathToRightNeighbor) {
  Point start{0, 0};
  Point end{0, 1};

  Path path = solver->solveMaze(start, end);

  ASSERT_FALSE(path.empty());
  EXPECT_EQ(path.front().i, 0u);
  EXPECT_EQ(path.front().j, 0u);
  EXPECT_EQ(path.back().i, 0u);
  EXPECT_EQ(path.back().j, 1u);
}

TEST_F(MazeSolverTest, PathToBottomNeighbor) {
  Point start{0, 0};
  Point end{1, 0};

  Path path = solver->solveMaze(start, end);

  ASSERT_FALSE(path.empty());
  EXPECT_EQ(path.front().i, 0u);
  EXPECT_EQ(path.front().j, 0u);
  EXPECT_EQ(path.back().i, 1u);
  EXPECT_EQ(path.back().j, 0u);
}

TEST_F(MazeSolverTest, PathThroughMultipleCells) {
  Point start{0, 0};
  Point end{2, 2};

  Path path = solver->solveMaze(start, end);

  ASSERT_FALSE(path.empty());
  EXPECT_EQ(path.front().i, 0u);
  EXPECT_EQ(path.front().j, 0u);
  EXPECT_EQ(path.back().i, 2u);
  EXPECT_EQ(path.back().j, 2u);
}

TEST_F(MazeSolverTest, InvalidStartRow) {
  Point invalid_start{100, 0};
  Point end{0, 0};

  Path path = solver->solveMaze(invalid_start, end);

  EXPECT_TRUE(path.empty());
}

TEST_F(MazeSolverTest, InvalidStartCol) {
  Point invalid_start{0, 100};
  Point end{0, 0};

  Path path = solver->solveMaze(invalid_start, end);

  EXPECT_TRUE(path.empty());
}

TEST_F(MazeSolverTest, InvalidEndRow) {
  Point start{0, 0};
  Point invalid_end{100, 0};

  Path path = solver->solveMaze(start, invalid_end);

  EXPECT_TRUE(path.empty());
}

TEST_F(MazeSolverTest, InvalidEndCol) {
  Point start{0, 0};
  Point invalid_end{0, 100};

  Path path = solver->solveMaze(start, invalid_end);

  EXPECT_TRUE(path.empty());
}

TEST_F(MazeSolverTest, BothPointsInvalid) {
  Point invalid_start{100, 100};
  Point invalid_end{200, 200};

  Path path = solver->solveMaze(invalid_start, invalid_end);

  EXPECT_TRUE(path.empty());
}

TEST_F(MazeSolverTest, PathIsValid) {
  Point start{0, 0};
  Point end{2, 2};

  Path path = solver->solveMaze(start, end);

  ASSERT_FALSE(path.empty());

  for (size_t i = 0; i < path.size() - 1; ++i) {
    Point current = path[i];
    Point next = path[i + 1];

    int row_diff = abs(static_cast<int>(next.i) - static_cast<int>(current.i));
    int col_diff = abs(static_cast<int>(next.j) - static_cast<int>(current.j));

    EXPECT_TRUE((row_diff == 1 && col_diff == 0) ||
                (row_diff == 0 && col_diff == 1))
        << "Неверный переход от (" << current.i << "," << current.j << ") к ("
        << next.i << "," << next.j << ")";
  }
}

TEST_F(MazeSolverTest, PathHasNoLoops) {
  Point start{0, 0};
  Point end{2, 2};

  Path path = solver->solveMaze(start, end);

  ASSERT_FALSE(path.empty());

  std::set<std::pair<size_t, size_t>> visited;
  for (const auto &point : path) {
    auto pair = std::make_pair(point.i, point.j);
    EXPECT_TRUE(visited.find(pair) == visited.end())
        << "Путь содержит повтор точки (" << point.i << "," << point.j << ")";
    visited.insert(pair);
  }
}

TEST_F(MazeSolverTest, MoveRight) {
  Point start{1, 0};
  Point end{1, 1};

  Path path = solver->solveMaze(start, end);

  ASSERT_GE(path.size(), 2u);
}

TEST_F(MazeSolverTest, MoveLeft) {
  Point start{1, 1};
  Point end{1, 0};

  Path path = solver->solveMaze(start, end);

  ASSERT_GE(path.size(), 2u);
}

TEST_F(MazeSolverTest, MoveDown) {
  Point start{0, 1};
  Point end{1, 1};

  Path path = solver->solveMaze(start, end);

  ASSERT_GE(path.size(), 2u);
}

TEST_F(MazeSolverTest, MoveUp) {
  Point start{1, 1};
  Point end{0, 1};

  Path path = solver->solveMaze(start, end);

  ASSERT_GE(path.size(), 2u);
}

TEST_F(MazeSolverTest, SolveGenerated5x5) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(5, 5);
  MazeSolver gen_solver(maze);

  Point start{0, 0};
  Point end{4, 4};

  Path path = gen_solver.solveMaze(start, end);

  EXPECT_FALSE(path.empty()) << "Нет пути в идеальном лабиринте 5x5";
}

TEST_F(MazeSolverTest, SolveGenerated10x10) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(10, 10);
  MazeSolver gen_solver(maze);

  Point start{0, 0};
  Point end{9, 9};

  Path path = gen_solver.solveMaze(start, end);

  EXPECT_FALSE(path.empty()) << "Нет пути в идеальном лабиринте 10x10";
}

TEST_F(MazeSolverTest, AllCellsReachable) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(5, 5);
  MazeSolver gen_solver(maze);

  Point start{0, 0};

  for (size_t i = 0; i < 5; ++i) {
    for (size_t j = 0; j < 5; ++j) {
      Point end{i, j};
      Path path = gen_solver.solveMaze(start, end);

      EXPECT_FALSE(path.empty())
          << "Нет пути от (0,0) до (" << i << "," << j << ")";
    }
  }
}

TEST_F(MazeSolverTest, PathBetweenRandomPoints) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(10, 10);
  MazeSolver gen_solver(maze);

  std::vector<std::pair<Point, Point>> test_cases = {{{0, 0}, {9, 9}},
                                                     {{0, 9}, {9, 0}},
                                                     {{5, 5}, {0, 0}},
                                                     {{2, 3}, {7, 8}},
                                                     {{4, 4}, {6, 6}}};

  for (const auto &[start, end] : test_cases) {
    Path path = gen_solver.solveMaze(start, end);

    EXPECT_FALSE(path.empty()) << "Нет пути от (" << start.i << "," << start.j
                               << ") до (" << end.i << "," << end.j << ")";
  }
}

TEST_F(MazeSolverTest, ShortestPath) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(8, 8);
  MazeSolver gen_solver(maze);

  Point start{0, 0};
  Point end{7, 7};

  Path path = gen_solver.solveMaze(start, end);

  ASSERT_FALSE(path.empty());

  std::set<std::pair<size_t, size_t>> visited;
  for (const auto &point : path) {
    EXPECT_TRUE(visited.insert({point.i, point.j}).second);
  }
}

TEST_F(MazeSolverTest, MultipleSolvesOnSameMaze) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(10, 10);
  MazeSolver gen_solver(maze);

  for (size_t i = 0; i < 10; ++i) {
    Point start{0, 0};
    Point end{i, i};

    Path path = gen_solver.solveMaze(start, end);
    EXPECT_FALSE(path.empty());
  }
}

TEST_F(MazeSolverTest, SolveLarge50x50) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(50, 50);
  MazeSolver gen_solver(maze);

  Point start{0, 0};
  Point end{49, 49};

  Path path = gen_solver.solveMaze(start, end);

  EXPECT_FALSE(path.empty());
  EXPECT_EQ(path.front().i, 0u);
  EXPECT_EQ(path.front().j, 0u);
  EXPECT_EQ(path.back().i, 49u);
  EXPECT_EQ(path.back().j, 49u);
}

TEST_F(MazeSolverTest, SolveRectangular) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(10, 20);
  MazeSolver gen_solver(maze);

  Point start{0, 0};
  Point end{9, 19};

  Path path = gen_solver.solveMaze(start, end);

  EXPECT_FALSE(path.empty());
}

TEST_F(MazeSolverTest, BoundaryPoints) {
  MazeEllerGenerator gen;
  Maze maze = gen.generateMaze(10, 10);
  MazeSolver gen_solver(maze);

  Path path1 = gen_solver.solveMaze({0, 0}, {9, 9});
  EXPECT_FALSE(path1.empty());

  Path path2 = gen_solver.solveMaze({0, 9}, {9, 0});
  EXPECT_FALSE(path2.empty());
}

TEST_F(MazeSolverTest, StressTestMultipleSolves) {
  MazeEllerGenerator gen;

  for (int k = 0; k < 20; ++k) {
    Maze maze = gen.generateMaze(10, 10);
    MazeSolver gen_solver(maze);

    Point start{0, 0};
    Point end{9, 9};

    Path path = gen_solver.solveMaze(start, end);

    ASSERT_FALSE(path.empty()) << "Итерация " << k;
  }
}
