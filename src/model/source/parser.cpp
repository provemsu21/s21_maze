#include "../include/parser.h"
#include <sstream>
#include <string>
#include <utility>

BaseParser::BaseParser(const std::string &filepath) {
  is_.open(filepath, std::ios::in);
  if (!is_.is_open()) {
    throw std::runtime_error("Cannot open file " + filepath);
  }
}

BaseParser::~BaseParser() { is_.close(); }

std::string BaseParser::getNextNonEmptyLine() {
  std::string line;
  while (std::getline(is_, line)) {
    line.erase(0, line.find_first_not_of(" \t\r\n"));
    line.erase(line.find_last_not_of(" \t\r\n") + 1);
    if (!line.empty())
      return line;
  }
  throw std::runtime_error("Unexpected end of file");
}

vector<int> BaseParser::parseLine(const std::string &line, bool check_values) {
  std::vector<int> row;
  std::istringstream iss(line);
  int val;
  while (iss >> val) {
    if (check_values && val != 0 && val != 1) {
      throw std::runtime_error("Invalid value in line: " + line +
                               ". Expected 0 or 1, got " + std::to_string(val));
    }
    row.push_back(val);
  }
  if (iss.fail() && !iss.eof()) {
    throw std::runtime_error("Invalid data format in line: " + line);
  }
  if (row.empty()) {
    throw std::runtime_error("No numbers found in line: " + line);
  }

  return row;
}

std::pair<int, int> BaseParser::parseMatrixSize() {
  std::pair<int, int> size;
  std::string line = getNextNonEmptyLine();
  std::vector<int> values = parseLine(line, false);
  size.first = values[0];
  size.second = values[1];

  if (values.size() != 2) {
    throw std::runtime_error("Invalid matrix size format. Expected: rows cols");
  }

  return size;
}

std::vector<std::vector<int>> BaseParser::parseMatrix(int rows, int cols) {
  std::vector<std::vector<int>> matrix;
  matrix.reserve(rows);
  for (int i = 0; i < rows; ++i) {
    std::string line = getNextNonEmptyLine();
    std::vector<int> row = parseLine(line);
    if (static_cast<int>(row.size()) != cols) {
      throw std::runtime_error(
          "Row " + std::to_string(i) +
          " has wrong number of columns. Expected: " + std::to_string(cols) +
          ", got: " + std::to_string(row.size()));
    }
    matrix.push_back(std::move(row));
  }

  return matrix;
}

std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>>
MazeParser::parseMazeFile() {
  auto [rows, cols] = parseMatrixSize();

  auto right_walls = parseMatrix(rows, cols);
  auto bottom_walls = parseMatrix(rows, cols);

  return {right_walls, bottom_walls};
}

vector<vector<int>> CaveParser::parseCaveFile() {
  auto [rows, cols] = parseMatrixSize();

  auto cave = parseMatrix(rows, cols);

  return cave;
}
