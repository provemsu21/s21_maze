#ifndef PARSER_H_
#define PARSER_H_

#include <exception>
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using std::vector;

class Parser {
private:
  std::ifstream is_;

  std::string getNextNonEmptyLine();
  vector<int> parseLine(const std::string &line, bool check_values = true);
  std::vector<std::vector<int>> parseMatrix(int rows, int cols);
  std::pair<int, int> parseMatrixSize();

public:
  Parser() = delete;
  explicit Parser(const std::string &filepath);
  ~Parser();

  std::pair<vector<vector<int>>, vector<vector<int>>> parseMazeFile();
};

#endif // PARSER_H_
