CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -I./model/include
SOURCES = main.cpp model/source/maze_generator.cpp \
		  model/source/parser.cpp \
		  model/source/maze_solver.cpp

all: clean
	$(CXX) $(CXXFLAGS) $(SOURCES) -o maze_test
	./maze_test

clean:
	rm -f maze_test

.PHONY: all run clean
