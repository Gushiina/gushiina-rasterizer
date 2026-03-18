/**
 * @file Matrix.hpp
 * @brief 矩阵类定义
 * @author Gushiina
 * @version 1.0
 */

#pragma once
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <initializer_list>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace rasterizer {

/**
 * @class RowProxy
 * @brief 矩阵行代理类
 * @details 用于实现Matrix的[]重载，使a[i][j]语法可用
 * @tparam T 数据类型
 * @tparam Cols 列数
 */
template <typename T, int Cols>
class RowProxy {
    T* row_data;  // 指向某一行的指针

   public:
    /**
     * @brief 下标访问运算符
     * @param col 列索引
     * @return 该行第col列的元素引用
     */
    T& operator[](int col) {
        return row_data[col];
    }
    const T& operator[](int col) const {
        return row_data[col];
    }
    /**
     * @brief 构造函数
     * @param data 指向行数据的指针
     */
    RowProxy(T* data) : row_data(data) {}
};  // class RowProxy 代理类

/**
 * @class Matrix
 * @brief N×M维矩阵类
 * @details 通用矩阵类，支持基本的矩阵运算
 * @tparam T 数据类型 (float, double, int等)
 * @tparam Rows 行数
 * @tparam Cols 列数
 */
template <typename T, int Rows, int Cols>
class Matrix {
   protected:
    T data[Rows * Cols];
    int insert_index_ = 0;  // 用于重载"<<" 可以实现分批输入

   public:
    // 让Vector可以访问protected成员
    /** @brief 友元声明，允许Vector访问Matrix的protected成员 */
    template <typename V, int N>
    friend class Vector;

    // ==================== 模板参数 ====================

    /** @brief 行数常量 */
    static constexpr int kRows = Rows;
    /** @brief 列数常量 */
    static constexpr int kCols = Cols;
    /** @brief 元素总数 = Rows × Cols */
    static constexpr int kSize = Rows * Cols;

    // ==================== 构造函数 ====================

    /**
     * @brief 默认构造函数
     * @details 构造一个矩阵，所有元素初始化为value
     * @param value 初始值，默认为T{}
     * 
     * @code
     * Matrix3f m;           // m是3×3零矩阵
     * Matrix3f m(1.0f);   // m是3×3全1矩阵
     * @endcode
     */
    Matrix(T value = T{}) {
        for (int i = 0; i < kSize; ++i) {
            data[i] = value;
        }
    }

    /**
     * @brief 初始化列表构造函数
     * @details 使用初始化列表构造矩阵
     * @param list 元素列表
     * 
     * @code
     * Matrix3f m({1, 2, 3, 4, 5, 6, 7, 8, 9});
     * @endcode
     */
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

    // ==================== 运算符 ====================

    /*---元素访问---*/
    /**
     * @brief 访问元素
     * @param row 行索引
     * @param col 列索引
     * @return 元素的引用
     * 
     * @code
     * Matrix3f m;
     * m(0, 0) = 1;  // 设置第0行第0列
     * float x = m(1, 2); // 获取第1行第2列
     * @endcode
     */
    T& operator()(int row, int col) {
        return data[row * kCols + col];
    }
    /**
     * @brief 访问元素（只读）
     * @param row 行索引
     * @param col 列索引
     * @return 元素的常量引用
     */
    const T& operator()(int row, int col) const {
        return data[row * kCols + col];
    }

    /**
     * @brief 代理类双方括号下标访问
     * @details 实现 a[i][j] 语法
     * @param row 行索引
     * @return 行代理对象
     */
    RowProxy<T, Cols> operator[](int row) {
        return RowProxy<T, Cols>(&data[row * Cols]);
    }

    /*---运算---*/
    /**
     * @brief 矩阵加法
     * @param mat 另一矩阵
     * @return 运算结果矩阵
     * @note 矩阵尺寸必须相同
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
     * @brief 矩阵减法
     * @param mat 另一矩阵
     * @return 运算结果矩阵
     * @note 矩阵尺寸必须相同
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
     * @brief 数乘: matrix * scalar
     * @param scalar 标量
     * @return 运算结果矩阵
     */
    Matrix operator*(T scalar) const {
        Matrix result;
        for (int i = 0; i < kSize; ++i) {
            result.data[i] = data[i] * scalar;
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
        if (kCols != mat.kRows) {
            throw std::runtime_error("A's Cols not equals B's Rows.");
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

    Matrix& operator<<(T value) {
        if (insert_index_ < kSize) {
            data[insert_index_++] = value;
        }
        if (insert_index_ >= kSize) {
            insert_index_ = 0;
        }
        return *this;
    }

    Matrix& operator,(T value) {
        return (*this) << value;
    }

    void reset_insert_index() { insert_index_ = 0; }

    // ---Method---

    /**
     * @brief 行列式
     * @return 该矩阵的行列式
     */
    T det() const {
        if (kCols != kRows) {
            throw std::runtime_error("this matrix is not square.");
        }

        // 1×1矩阵
        if (kRows == 1 && kCols == 1) {
            return data[0];
        }

        // 2×2矩阵
        if (kRows == 2 && kCols == 2) {
            return data[0] * data[3] - data[1] * data[2];
        }
        // 3×3矩阵
        if (kRows == 3 && kCols == 3) {
            return data[0] * data[4] * data[8] + data[1] * data[5] * data[6] + data[2] * data[3] * data[7] - data[2] * data[4] * data[6] - data[1] * data[3] * data[8] - data[0] * data[5] * data[7];
        }

        // 4×4及以上暂不支持
        return T{};
    }

    /**
     * @brief 矩阵转置
     * @return 该矩阵的转置矩阵
     */
    Matrix<T, kCols, kRows> transpose() const {
        Matrix<T, kCols, kRows> result(T{});
        for (int i = 0; i < kRows; ++i) {
            for (int j = 0; j < kCols; ++j) {
                result(j, i) = (*this)(i, j);
            }
        }
        return result;
    }

    /**
     * @brief 矩阵求逆
     * @return 该矩阵的逆
     */
    Matrix<T, Rows, Cols> inverse() const {
        // 先检查是否为方阵
        if (kRows != kCols) {
            throw std::runtime_error("Matrix is not square, cannot invert");
        }
        // 高斯约旦法（4×4及以上需要非奇异，否则会除以0）
        const int n = kRows;  // 矩阵维度（行数=列数，因为是方阵）

        // 第1步：创建增广矩阵

        // 增广矩阵 = [A | I]，大小是 n × 2n
        // 左边是原矩阵A，右边是单位矩阵I
        // 例如 3×3 矩阵的增广矩阵：
        // [a b c | 1 0 0]
        // [d e f | 0 1 0]
        // [g h i | 0 0 1]
        // 使用一维vector保持连续内存，提高缓存命中率
        // a[i][j] -> aug[i * (2*n) + j]
        std::vector<T> aug(n * n * 2);

        // 第2步：填入原矩阵A（左半部分）

        for (int i = 0; i < n; ++i) {       // 遍历每一行
            for (int j = 0; j < n; ++j) {   // 遍历每一列
                // aug[i][j]
                aug[i * (2 * n) + j] = (*this)(i, j);  // 把原矩阵的元素填入左半部分
            }
        }

        // 第3步：填入单位矩阵I（右半部分）

        for (int i = 0; i < n; ++i) {      // 遍历每一行
            for (int j = 0; j < n; ++j) {  // 遍历每一列
                if (i == j) {              // 对角线位置填1
                    // aug[i][j+n]
                    aug[i * (2 * n) + j + n] = T{1};  // 右半部分的列索引要偏移n
                } else {                   // 非对角线位置填0
                    // aug[i][j+n]
                    aug[i * (2 * n) + j + n] = T{};
                }
            }
        }

        // 第4步：高斯-约旦消元

        // 目标：把左边的A变成单位矩阵I，同时右边自动变成A的逆矩阵
        for (int k = 0; k < n; ++k) {  // 遍历对角线单位
            // 寻找主元（绝对值最大）
            // 寻找当前对角线元素所在列的最大值 之后让这个最大值所在的行交换变为第0行
            int max_row = k;
            for (int i = k; i < n; ++i) {
                // aug[max_row][k] < aug[i][k]
                if (std::abs(aug[max_row * (2 * n) + k]) < std::abs(aug[i * (2 * n) + k])) {
                    max_row = i;
                }
            }  // max_row已经指向了该列最大数所在的行了

            // 交换当前第k行和第max_row行的元素（整个增广矩阵）
            for (int j = 0; j < 2 * n; ++j) {
                // swap(aug[max_row][j], aug[k][j])
                std::swap(aug[max_row * (2 * n) + j], aug[k * (2 * n) + j]);
            }

            // 对当前行归一化(使主元为1)（整个行）
            // aug[k][k]
            T pivot = aug[k * (2 * n) + k];
            if (std::abs(pivot) < std::numeric_limits<T>::epsilon()) {
                throw std::runtime_error("Matrix is singular, cannot invert");
            }
            for (int j = 0; j < 2 * n; ++j) {
                // aug[k][j] /= pivot
                aug[k * (2 * n) + j] /= pivot;
            }

            for (int i = 0; i < n; ++i) {
                if (i != k) {
                    // aug[i][k]
                    T factor = aug[i * (2 * n) + k];
                    for (int j = 0; j < 2 * n; ++j) {
                        // aug[i][j] = aug[i][j] - factor * aug[k][j]
                        aug[i * (2 * n) + j] = aug[i * (2 * n) + j] - (factor * aug[k * (2 * n) + j]);
                    }
                }
            }
        }  // 对角线元素遍历完毕
        // 取出右侧
        Matrix<T, Rows, Cols> result;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                // aug[i][j+n]
                result[i][j] = aug[i * (2 * n) + j + n];
            }
        }
        return result;
    }  // invers end

    /**
     * @brief 近似运算：把接近0的值设为0（精度1e-5）
     * @return 近似后的矩阵
     */
    Matrix<T, Rows, Cols> approximate() const {
        Matrix<T, Rows, Cols> result = (*this);
        const T epsilon = T{1e-5f};
        for (int i = 0; i < kSize; ++i) {
            T val = data[i];
            if (std::abs(val) <= epsilon) {
                val = T{};
            }
            result.data[i] = val;
        }
        return result;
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