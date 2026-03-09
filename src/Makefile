CXX        = g++
CXXFLAGS   = -std=c++20 -Wall -Wextra -I./model/include
TEST_FLAGS = -lgtest -lgtest_main -pthread
LCOV_FLAGS = --ignore-errors inconsistent \
             --ignore-errors mismatch \
             --ignore-errors unused

PREFIX      ?= $(HOME)/.local
INSTALL_DIR  = $(PREFIX)/bin

BUILD_DIR   = build
DIST_NAME   = A1_Maze
DIST_DIR    = $(DIST_NAME)

TEST_SOURCES = tests/test_MazeGenerator.cpp \
               tests/test_MazeSolver.cpp \
               tests/test_Cave.cpp

MODEL_SOURCES = model/source/maze_generator.cpp \
                model/source/cave.cpp \
                model/source/model.cpp \
                model/source/parser.cpp \
                model/source/maze_solver.cpp

WEB_SOURCES = http/server.cpp controller/controller.cpp

INFO          = test.info
INFO_FILTERED = test_filtered.info

UNAME := $(shell uname)

.PHONY: all install uninstall clean dvi dist tests gcov_report clang clang-fix
all: $(BUILD_DIR)
	cmake --build $(BUILD_DIR) --parallel

$(BUILD_DIR):
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release

install: all
	@mkdir -p $(INSTALL_DIR)
	cp $(BUILD_DIR)/main $(INSTALL_DIR)/$(DIST_NAME)
	@echo "Downloaded: $(INSTALL_DIR)/$(DIST_NAME)"

uninstall:
	rm -f $(INSTALL_DIR)/$(DIST_NAME)
	@echo "Deleted: $(INSTALL_DIR)/$(DIST_NAME)"

web:
	$(CXX) $(CXXFLAGS) $(WEB_SOURCES) $(MODEL_SOURCES) -o web

clean:
	rm -rf $(BUILD_DIR) run_tests web\
	       *.gcda *.gcno *.info $(INFO_FILTERED) \
	       report $(DIST_DIR) $(DIST_NAME).tar.gz docs*

dvi:
	@if command -v doxygen >/dev/null 2>&1; then \
	    echo "Генерация документации через Doxygen..."; \
	    doxygen Doxyfile; \
	    open docs/html/index.html 2>/dev/null || xdg-open docs/html/index.html 2>/dev/null || true; \
	else \
	    echo "Doxygen не найден, конвертирую README в HTML..."; \
	    mkdir -p docs; \
	    if command -v pandoc >/dev/null 2>&1; then \
	        pandoc README_RUS.md -o docs/index.html; \
	    else \
	        echo "<html><body><pre>$$(cat README_RUS.md)</pre></body></html>" > docs/index.html; \
	    fi; \
	    open docs/index.html 2>/dev/null || xdg-open docs/index.html 2>/dev/null || true; \
	fi

dist: clean
	mkdir -p $(DIST_DIR)
	cp -r \
	    controller \
	    model \
	    view \
	    tests \
	    main.cpp \
	    CMakeLists.txt \
	    Makefile \
	    ../README_RUS.md \
	    $(DIST_DIR)/
	tar -czf $(DIST_NAME).tar.gz $(DIST_DIR)
	rm -rf $(DIST_DIR)
	@echo "Archive created: $(DIST_NAME).tar.gz"

tests:
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) $(MODEL_SOURCES) $(TEST_FLAGS) -o run_tests
	./run_tests

run-web:
	./web

run-app:
	./build/main

gcov_report: clean
	$(CXX) $(CXXFLAGS) --coverage \
	    $(TEST_SOURCES) $(MODEL_SOURCES) $(TEST_FLAGS) -o run_tests
	./run_tests
	lcov -t "test" -o $(INFO) -c -d ./ --no-external $(LCOV_FLAGS)
	lcov --remove $(INFO) \
	    '*/tests/*' \
	    '*/model/include/matrix.h' \
	    '*/model/include/maze.h' \
	    '*/model/include/maze_services.h' \
	    '*/model/include/parser.h' \
	    '*/model/source/parser.cpp' \
		'*/model/source/model.cpp' \
		'*/model/include/cave_services.h' \
		'*/model/include/cave.h' \
	    --output-file $(INFO_FILTERED) $(LCOV_FLAGS)
	genhtml -o report $(INFO_FILTERED) $(LCOV_FLAGS)
	open report/index.html 2>/dev/null || xdg-open report/index.html 2>/dev/null || true

clang:
	@clang-format -n -style=Google \
		    model/source/*.cpp \
		    model/include/*.h \
		    controller/*.cpp \
		    controller/*.h \
			http/*.cpp \
			http/*.h \
			tests/*.cpp \
		    view/source/**/*.cpp \
		    view/include/**/*.h \
		    main.cpp
clang-fix:
	@clang-format -i -style=Google \
		    model/source/*.cpp \
		    model/include/*.h \
		    controller/*.cpp \
		    controller/*.h \
			http/*.cpp \
			http/*.h \
		    view/source/**/*.cpp \
		    view/include/**/*.h \
            tests/*.cpp \
		    main.cpp

leak-check:
ifeq ($(UNAME), Linux)
	valgrind --leak-check=full ./run_tests
else
	leaks --atExit -- ./run_tests
endif

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem \
	    --std=c++20 model/ controller/
