#ifndef MODEL_INCLUDE_POINT_H_
#define MODEL_INCLUDE_POINT_H_

#include <cstddef>

/// @brief Точка на сетке лабиринта/пещеры (строка, столбец).
struct Point {
  size_t i, j;
  bool operator==(const Point &oth) const { return i == oth.i && j == oth.j; }
  bool operator!=(const Point &oth) const { return i != oth.i || j != oth.j; }
};

#endif  // MODEL_INCLUDE_POINT_H_
