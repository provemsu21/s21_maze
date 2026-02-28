#ifndef MODEL_INCLUDE_PARSER_H_
#define MODEL_INCLUDE_PARSER_H_

#include <exception>
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using std::vector;

/// @brief Базовый класс парсера текстовых файлов с матрицами.
/// @details Файл содержит строку «rows cols», затем одну или несколько матриц
///          из нулей и единиц, разделённых пустыми строками.
class BaseParser {
 protected:
  std::ifstream is_;

  std::string getNextNonEmptyLine();
  vector<int> parseLine(const std::string &line, bool check_values = true);
  std::vector<std::vector<int>> parseMatrix(int rows, int cols);
  std::pair<int, int> parseMatrixSize();

  explicit BaseParser(const std::string &filepath);

 public:
  BaseParser() = delete;

  virtual ~BaseParser();
};

/// @brief Парсер файла лабиринта (две матрицы: правые и нижние стены).
class MazeParser : public BaseParser {
 public:
  explicit MazeParser(const std::string &filepath) : BaseParser(filepath) {}
  std::pair<vector<vector<int>>, vector<vector<int>>> parseMazeFile();
};

/// @brief Парсер файла пещеры (одна матрица 0/1).
class CaveParser : public BaseParser {
 public:
  explicit CaveParser(const std::string &filepath) : BaseParser(filepath) {}
  vector<vector<int>> parseCaveFile();
};

#endif  // MODEL_INCLUDE_PARSER_H_
