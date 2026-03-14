#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>

namespace rasterizer {
template <typename T, int Rows, int Cols>
class Matrix {
   protected:
    T data[Rows * Cols];  // 1D array to store all matrix elements

   public:
    // ---Template Parameters---

    static constexpr int kRows = Rows;
    static constexpr int kCols = Cols;
    static constexpr int kSize = Rows * Cols;

    // ---Constructors---

    // Default constructor
    Matrix(T value = T{}) {
        for (int i = 0; i < kSize; ++i) {
            data[i] = value;
        }
    }

    // Initializer list constructor
    Matrix(std::initializer_list<T> list) {
        auto it = list.begin();
        for (int i = 0; i < kSize; ++i) {
            if (it != list.end()) {
                data[i] = *it++;
            } else {
                data[i] = 0;
            }
        }
    }

    
    // ---Operators---

    /*---访问---*/
    /**
     * @brief 访问元素 / Access element
     * @param row 行索引 / Row index
     * @param col 列索引 / Column index
     * @return 元素的引用 / Reference to element
     */
    T& operator()(int row, int col) {
        return data[row * kCols + col];
    }
    /**
     * @brief 访问元素（只读） / Access element (read-only)
     * @param row 行索引 / Row index
     * @param col 列索引 / Column index
     * @return 元素的常量引用 / Const reference to element
     */
    const T& operator()(int row, int col) const {
        return data[row * kCols + col];
    }

 






    /*---运算---*/
    /**
     * @brief 矩阵加法 / Matrix addition
     * @param mat 另一矩阵 / Another matrix
     * @return 运算结果 / Result matrix
     */
    Matrix operator+(const Matrix& mat) const {
        // Compile-time check
        static_assert(mat.kRows == kRows && mat.kCols == kCols,
                      "Matrix size mismatch for addition");

        Matrix result;
        for (int i = 0; i < kSize; ++i) {
            result.data[i] = data[i] + mat.data[i];
        }
        return result;
    }
    /**
     * @brief 矩阵减法 / Matrix subtraction
     * @param mat 另一矩阵 / Another matrix
     * @return 运算结果 / Result matrix
     */
    Matrix operator-(const Matrix& mat) const {
        // Compile-time check
        static_assert(mat.kRows == kRows && mat.kCols == kCols,
                      "Matrix size mismatch for addition");

        Matrix result;
        for (int i = 0; i < kSize; ++i) {
            result.data[i] = data[i] - mat.data[i];
        }
        return result;
    }

    /**
     * @brief 数乘: scalar * matrix / Scalar multiplication: scalar * matrix
     * @param scalar 标量 / Scalar value
     * @param mat 矩阵 / Matrix
     * @return 运算结果 / Result matrix
     */
    friend Matrix operator*(T scalar, const Matrix& mat) {
        Matrix result;
        for (int i = 0; i < mat.kSize; ++i) {
            result.data[i] = scalar * mat.data[i];
        }
        return result;
    }

    /**
     * @brief 简易矩阵乘法 / Matrix multiplication
     * @param mat 另一矩阵 / Another matrix
     * @return 运算结果 / Result matrix
     */
    template <int N>
    Matrix<T, Rows, N> operator*(const Matrix<T, Cols, N>& mat) const {
        if(kCols != mat.kRows) {
            throw std::runtime_error
            ("A's Cols not equals B's Rows.");
        }

        Matrix<T, Rows, N> result(T{});
        // 若乘法是AB，则this是A 而mat为B cij = sigma k:1->n aik*bkj;
        int m = kRows;      // m是A矩阵的总行数
        int s = mat.kCols;  // s是B矩阵的总列数
        int n = kCols;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < s; ++j) {
                auto sum = T{};
                for (int k = 0; k < n; ++k) {
                    sum += (*this)(i, k) * mat(k, j);
                }
                result(i, j) = sum;
            }
        }
        return result;
    }

    // ---Method---
    
     /**
     * @brief 行列式
     * @return 该矩阵的行列式
     */
    T det() const {

        if (kCols!=kRows) {
            throw std::runtime_error
            ("this matrix is not square.");
        }

        // 简单情况直接算出结果
        if (kRows == 2 && kCols == 2) {
            return data[0] * data[3] - data[1] * data[2];
        }
        if (kRows == 3 && kCols == 3) {
            return data[0] * data[4] * data[8]
                 + data[1] * data[5] * data[6]
                 + data[2] * data[3] * data[7]
                 - data[2] * data[4] * data[6]
                 - data[1] * data[3] * data[8]
                 - data[0] * data[5] * data[7];
        }
        // 更复杂的情况用拉普拉斯展开
        T result = T{};
        for (int j = 0; j < kCols; ++j) {
            Matrix<T, kRows - 1, kCols - 1> minor;
            for (int i = 1; i < kRows; ++i) {
                for (int k = 0; k < j; ++k) {
                    minor(i - 1, k) = (*this)(i, k);
                }
                for (int k = j + 1; k < kCols; ++k) {
                    minor(i - 1, k - 1) = (*this)(i, k);
                }
            }
            T cofactor = minor.det();
            if (j % 2 == 1) cofactor = -cofactor;
            result += (*this)(0, j) * cofactor;
        }
        return result;
    }

    /**
     * @brief 矩阵转置
     * @return 该矩阵的转置矩阵
     */
    Matrix<T, kCols, kRows> transpose() const {
        Matrix<T, kCols, kRows> result(T{});
        for (int i = 0; i < kRows; ++i) {
            for (int j = 0; j < kCols; ++j) {
                result(j,i) = (*this)(i,j);
            }
        }
        return result;
    }

    /**
     * @brief 矩阵求逆
     * @return 该矩阵的逆
     */
    Matrix inverse() const {
        if (det() == T{}) {
            throw std::runtime_error("Matrix is singular, cannot invert");
        }
        
        // 高斯-约旦消元法实现
        
    }

};  // class Matrix<T>

// ---Type Aliases---
// 2x2
using Matrix2 = Matrix<int, 2, 2>;
using Matrix2f = Matrix<float, 2, 2>;
using Matrix2d = Matrix<double, 2, 2>;

// 3x3
using Matrix3 = Matrix<int, 3, 3>;
using Matrix3f = Matrix<float, 3, 3>;
using Matrix3d = Matrix<double, 3, 3>;

// 4x4
using Matrix4 = Matrix<int, 4, 4>;
using Matrix4f = Matrix<float, 4, 4>;
using Matrix4d = Matrix<double, 4, 4>;



}  // namespace rasterizer