#ifndef MODEL_INCLUDE_CAVE_SERVICES_H_
#define MODEL_INCLUDE_CAVE_SERVICES_H_

#include <fstream>
#include <string>
#include <type_traits>

#include "cave.h"
#include "matrix.h"
#include "parser.h"

class CaveLoader {
 public:
  Cave loadCaveFromFile(const std::string &filepath) {
    CaveParser parser(filepath);
    auto cave_vec = parser.parseCaveFile();

    size_t rows = cave_vec.size();
    size_t cols = cave_vec[0].size();

    Matrix cave_mat(std::move(cave_vec), rows, cols);

    Cave cave(std::move(cave_mat), 3, 4, 50);

    return cave;
  }
};

class CaveSaver {
 private:
  void writeMatrix(std::ofstream &os, const Matrix<int> &matrix) {
    size_t rows = matrix.getRows();
    size_t cols = matrix.getCols();
    for (size_t i = 0; i < rows; ++i) {
      for (size_t j = 0; j < cols; ++j) {
        os << matrix.at(i, j);
        if (j != cols - 1) {
          os << " ";
        }
      }
      os << "\n";
    }
  }

 public:
  void saveCaveToFile(const Cave &cave, const std::string &filepath) {
    std::ofstream os(filepath, std::ios::out);
    if (!os.is_open()) {
      throw std::runtime_error("Cannot open file " + filepath);
    }

    size_t rows = cave.getRows();
    size_t cols = cave.getCols();

    os << rows << " " << cols << "\n";

    writeMatrix(os, cave.getCave());

    os.close();
  }
};

#endif  // MODEL_INCLUDE_CAVE_SERVICES_H_
