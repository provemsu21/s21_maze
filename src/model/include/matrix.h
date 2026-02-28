#ifndef MODEL_INCLUDE_MATRIX_H_
#define MODEL_INCLUDE_MATRIX_H_

#include <stdexcept>
#include <utility>
#include <vector>

/// @brief Двумерная матрица фиксированного максимального размера 50x50.
/// @tparam T Тип элементов матрицы.
template <typename T>
class Matrix {
 private:
  static constexpr size_t MAX_N_SIZE_ = 50;
  static constexpr size_t MAX_M_SIZE_ = 50;

  std::vector<std::vector<T>> matrix_;

  size_t n_ = 10;
  size_t m_ = 10;

 public:
  Matrix() = default;
  explicit Matrix(std::vector<std::vector<T>> &&data, size_t n, size_t m)
      : matrix_(std::move(data)), n_(n), m_(m) {
    if (n_ > MAX_N_SIZE_ || m_ > MAX_M_SIZE_) {
      throw std::out_of_range("Invalid Maze's size. (N or M bigger than 50)");
    }
  }
  Matrix(size_t n, size_t m) : n_(n), m_(m) {  // MyObj
    if (n_ > MAX_N_SIZE_ || m_ > MAX_M_SIZE_) {
      throw std::out_of_range("Invalid Maze's size. (N or M bigger than 50)");
    }
    matrix_.resize(n_);
    for (auto &row : matrix_) {
      row.resize(m_);
    }
  }

  Matrix(size_t n, size_t m, const T &default_value) : n_(n), m_(m) {
    if (n_ > MAX_N_SIZE_ || m_ > MAX_M_SIZE_) {
      throw std::out_of_range("Invalid Maze's size. (N or M bigger than 50)");
    }
    matrix_.resize(n_, std::vector<T>(m_, default_value));
  }

  Matrix(const Matrix &other)
      : matrix_(other.matrix_), n_(other.n_), m_(other.m_) {}
  Matrix &operator=(const Matrix &other) {
    if (this != &other) {
      matrix_ = other.matrix_;
      n_ = other.n_;
      m_ = other.m_;
    }

    return *this;
  }

  Matrix(Matrix &&other) noexcept
      : matrix_(std::move(other.matrix_)), n_(other.n_), m_(other.m_) {
    other.n_ = 0;
    other.m_ = 0;
  }

  Matrix &operator=(Matrix &&other) noexcept {
    if (this != &other) {
      matrix_ = std::move(other.matrix_);
      n_ = other.n_;
      m_ = other.m_;
      other.n_ = 0;
      other.m_ = 0;
    }

    return *this;
  }

  ~Matrix() = default;

  T &at(size_t i, size_t j) {
    if (i >= n_ || j >= m_) {
      throw std::out_of_range("Index out of bounds");
    }
    return matrix_[i][j];
  }

  const T &at(size_t i, size_t j) const {
    if (i >= n_ || j >= m_) {
      throw std::out_of_range("Index out of bounds");
    }
    return matrix_[i][j];
  }

  size_t getRows() const { return n_; }
  size_t getCols() const { return m_; }
};

#endif  // MODEL_INCLUDE_MATRIX_H_
