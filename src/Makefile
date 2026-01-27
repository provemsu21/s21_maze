CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -I./model/include
TEST_FLAGS = -lgtest -lgtest_main -pthread
LCOV_FLAGS = --ignore-errors inconsistent --ignore-errors mismatch --ignore-errors unused
TEST_SOURCES = tests/test_MazeGenerator.cpp \
			   tests/test_MazeSolver.cpp
SOURCES = model/source/maze_generator.cpp \
		  model/source/parser.cpp \
		  model/source/maze_solver.cpp
MAIN_SOURCE = main.cpp

all: clean
	$(CXX) $(CXXFLAGS) $(MAIN_SOURCE) $(SOURCES) -o maze_test
	./maze_test

test:
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) $(SOURCES) $(TEST_FLAGS) -o run_tests

run-test: test
	./run_tests

clean:
	rm -rf maze_test *gcda *gcno *.info run_tests build report

.PHONY: all tests run clean

INFO = test.info

gcov_report: clean add_coverage_flag test run-test
	@lcov -t "test" -o $(INFO) -c -d ./ --no-external $(LCOV_FLAGS)
	lcov --remove $(INFO) \
	        '*/tests/*' \
			'*/model/include/matrix.h' \
			'*/model/include/maze.h' \
			'*/model/include/maze_services.h' \
			'*/model/include/parser.h' \
			'*/model/source/parser.cpp' \
			--output-file test_filtered.info $(LCOV_FLAGS)
	@genhtml -o report test_filtered.info $(LCOV_FLAGS)
	open report/index.html
add_coverage_flag:
	$(eval CXXFLAGS += --coverage)
	$(eval LDFLAGS += --coverage)
