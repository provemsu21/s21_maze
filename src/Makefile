CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -I./model/include

all: clean
	$(CXX) $(CXXFLAGS) main.cpp model/source/parser.cpp -o maze_test
	./maze_test

clean:
	rm -f maze_test

.PHONY: all run clean
