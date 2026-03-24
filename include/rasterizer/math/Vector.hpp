/**
 * @file Vector.hpp
 * @brief 向量类定义
 * @author Gushiina
 * @version 1.0
 */

#pragma once
#include <type_traits>
#include <cmath>
#include "rasterizer/math/Matrix.hpp"

namespace rasterizer {

/**
 * @class Vector
 * @brief N维向量类
 * @details 向量是Matrix的封装，提供便捷的向量运算如点积、叉积、归一化和坐标访问
 * @tparam T 数据类型 (float, double, int等)
 * @tparam N 维度 (2, 3, 4)
 * 
 * @note 2D向量有x, y分量
 * @note 3D向量有x, y, z分量
 * @note 4D向量有x, y, z, w分量（齐次坐标）
 * 
 * @example
 * @code
 * Vector3f v({1, 2, 3});
 * float len = v.length();
 * Vector3f n = v.normalize();
 * @endcode
 */
template <typename T, int N>
class Vector {
   private:
    /** @brief 内部矩阵存储 */
    Matrix<T, N, 1> data;  // 底层存储

   public:
    // ==================== 构造函数 ====================

    /**
     * @brief 默认构造函数
     * @details 创建一个零向量
     * 
     * @code
     * Vector3f v;  // v = (0, 0, 0)
     * @endcode
     */
    Vector() : data() {}                                   

    /**
     * @brief 单参数构造函数
     * @details 创建一个所有分量都为该标量值的向量
     * 
     * @param value 所有分量的值
     * 
     * @code
     * Vector3f v(1);  // v = (1, 1, 1)
     * @endcode
     */
    Vector(T value) : data(value) {}                        

    /**
     * @brief 初始化列表构造函数
     * @details 使用初始化列表创建向量
     * 
     * @param list 值列表
     * 
     * @code
     * Vector3f v({1, 2, 3});  // v = (1, 2, 3)
     * @endcode
     */
    Vector(std::initializer_list<T> list) : data(list) {} 

    /** 
     * @brief 从Matrix构造
     * @details 从列矩阵创建向量
     * 
     * @param mat Matrix<T, N, 1>类型矩阵
     * 
     * @code
     * Matrix<float, 3, 1> m({1, 2, 3});
     * Vector3f v(m);  // v = (1, 2, 3)
     * @endcode
     */
    Vector(const Matrix<T, N, 1>& mat) : data(mat) {}

    // ==================== 类型转换 ====================

    /**
     * @brief 转换为Matrix
     * @details 隐式转换运算符，转换为Matrix<T, N, 1>
     * 
     * @return 该向量的矩阵表示
     * 
     * @code
     * Vector3f v({1, 2, 3});
     * Matrix3f m = v;  // m是3×1列矩阵
     * @endcode
     */
    operator Matrix<T, N, 1>() const { return data; }

    /**
     * @brief 转换为Vector3f
     * @details 取前三个分量，仅在N >= 3时有效
     * 
     * @return Vector3f 前三个分量组成的3D向量
     */
    template <int M = N>
    typename std::enable_if<M >= 3, Vector<T, 3>>::type toVector3() const {
        return Vector<T, 3>({data(0, 0), data(1, 0), data(2, 0)});
    }

    // ==================== 元素访问 ====================

    /**
     * @brief 下标运算符
     * @details 按索引访问元素
     * 
     * @param i 索引 (0到N-1)
     * @return 索引i处元素的引用
     * 
     * @code
     * Vector3f v({1, 2, 3});
     * float x = v[0];  // x = 1
     * v[1] = 10;       // v = (1, 10, 3)
     * @endcode
     */
    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }

    /**
     * @brief 函数调用运算符
     * @details 元素访问（另一种语法）
     * 
     * @param i 索引 (0到N-1)
     * @return 索引i处元素的引用
     * 
     * @code
     * Vector3f v({1, 2, 3});
     * float x = v(0);  // x = 1
     * @endcode
     */
    T& operator()(int i) { return data(i, 0); }
    const T& operator()(int i) const { return data(i, 0); }

    // ==================== 坐标访问 ====================

    /**
     * @brief X分量（第一个分量）
     * @return X分量的引用
     * 
     * @note 所有维度向量都可用
     * 
     * @code
     * Vector3f v({1, 2, 3});
     * float x = v.x();  // x = 1
     * @endcode
     */
    T& x() { return data(0, 0); }
    const T& x() const { return data(0, 0); }

    /**
     * @brief Y分量（第二个分量）
     * @return Y分量的引用
     * 
     * @note 所有维度向量都可用
     * 
     * @code
     * Vector3f v({1, 2, 3});
     * float y = v.y();  // y = 2
     * @endcode
     */
    T& y() { return data(1, 0); }
    const T& y() const { return data(1, 0); }

    /**
     * @brief Z分量（第三个分量）
     * @return Z分量的引用
     * 
     * @note 仅3D和4D向量可用
     * 
     * @code
     * Vector3f v({1, 2, 3});
     * float z = v.z();  // z = 3
     * @endcode
     */
    template <int M = N>
    typename std::enable_if<M >= 3, T&>::type z() { return data(2, 0); }
    template <int M = N>
    typename std::enable_if<M >= 3, const T&>::type z() const { return data(2, 0); }

    /**
     * @brief W分量（第四个分量，齐次坐标）
     * @return W分量的引用
     * 
     * @note 仅4D向量可用
     * 
     * @code
     * Vector4f v({1, 2, 3, 1});
     * float w = v.w();  // w = 1
     * @endcode
     */
    template <int M = N>
    typename std::enable_if<M >= 4, T&>::type w() { return data(3, 0); }
    template <int M = N>
    typename std::enable_if<M >= 4, const T&>::type w() const { return data(3, 0); }

    // ==================== 向量运算 ====================

    /**
     * @brief 点积
     * @details 计算两个向量的点积: a·b = Σ(ai * bi)
     * 
     * @param other 另一个同维度向量
     * @return T 点积结果（标量）
     * 
     * @code
     * Vector3f a({1, 2, 3});
     * Vector3f b({4, 5, 6});
     * float d = a.dot(b);  // d = 1*4 + 2*5 + 3*6 = 32
     * @endcode
     */
    T dot(const Vector& other) const {
        T result = T{};
        for (int i = 0; i < N; ++i) {
            result += (*this)(i) * other(i);
        }
        return result;
    }

    /**
     * @brief 夹角余弦
     * @details 计算两个向量的夹角余弦值: cosθ = (a·b) / (|a| × |b|)
     * 
     * @param other 另一个同维度向量
     * @return T 夹角余弦值（-1到1之间）
     * 
     * @code
     * Vector3f a({1, 0, 0});
     * Vector3f b({0, 1, 0});
     * float cos = a.angle_cos(b);  // cos = 0 (90度)
     * @endcode
     */
    T angle_cos(const Vector& other) const {
        T len1 = length();
        T len2 = other.length();
        const T epsilon = T{1e-6f};
        if (std::abs(len1) < epsilon || std::abs(len2) < epsilon) {
            throw std::runtime_error("Cannot compute angle for zero vector");
        }
        return dot(other) / (len1 * len2);
    }

    /**
     * @brief 向量长度（模）
     * @details 计算欧几里得长度: |v| = √(x² + y² + z² + ...)
     * 
     * @return T 向量的长度
     * 
     * @code
     * Vector3f v({3, 4, 0});
     * float len = v.length();  // len = 5 (3-4-5三角形)
     * @endcode
     */
    T length() const {
        T quad_sum = T{};
        for (int i = 0; i < N; ++i) {
            quad_sum += (*this)(i) * (*this)(i);
        }
        return std::sqrt(quad_sum);
    }

    /**
     * @brief 归一化
     * @details 返回一个单位向量（长度=1），方向不变
     * 
     * @return Vector 归一化后的向量
     * @throws std::runtime_error 如果向量为零（无法归一化）
     * 
     * @code
     * Vector3f v({3, 4, 0});
     * Vector3f n = v.normalize();  // n = (0.6, 0.8, 0)
     * @endcode
     */
    Vector<T, N> normalize() const {
        const T epsilon = T{1e-6f};
        T len = length();
        if (std::abs(len) < epsilon) {
            throw std::runtime_error("Cannot normalize zero vector");
        }
        return data * (T{1} / len);
    }

    /**
     * @brief 转换为对角矩阵
     * @details 创建N×N对角矩阵，向量元素放在对角线上
     * 
     * @return Matrix<T, N, N> 对角矩阵
     * 
     * @code
     * Vector3f v({1, 2, 3});
     * Matrix3f m = v.diagonal();
     * // m = | 1 0 0 |
     * //     | 0 2 0 |
     * //     | 0 0 3 |
     * @endcode
     */
    Matrix<T, N, N> diagonal() const {
        Matrix<T, N, N> result(T{});
        for (int i = 0; i < N; ++i) {
            result(i, i) = (*this)(i);
        }
        return result;
    }

    /**
     * @brief 叉积（仅3D）
     * @details 计算叉积: a × b
     * 
     * @param other 另一个3D向量)
     * @return Vector 叉积结果（3D向量）
     * 
     * @note 仅3D向量可用
     * 
     * @code
     * Vector3f a({1, 0, 0});
     * Vector3f b({0, 1, 0});
     * Vector3f c = a.cross(b);  // c = (0, 0, 1)
     * @endcode
     */
    template <int M = N>
    typename std::enable_if<M == 3, Vector>::type cross(const Vector& other) const {
        Vector result;
        result(0) = (*this)(1) * other(2) - (*this)(2) * other(1);
        result(1) = (*this)(2) * other(0) - (*this)(0) * other(2);
        result(2) = (*this)(0) * other(1) - (*this)(1) * other(0);
        return result;
    }

    /**
     * @brief 叉积（仅2D，返回标量）
     * @details 计算2D叉积（也称为垂直点积）
     * 
     * @param other 另一个2D向量
     * @return T 叉积结果（标量，表示z分量）
     * 
     * @note 仅2D向量可用
     * 
     * @code
     * Vector2f a({1, 2});
     * Vector2f b({3, 4});
     * float c = a.cross(b);  // c = 1*4 - 2*3 = -2
     * @endcode
     */
    template <int M = N>
    typename std::enable_if<M == 2, T>::type cross(const Vector& other) const {
        return (*this)(0) * other(1) - (*this)(1) * other(0);
    }

    // ==================== 运算符重载 ====================

    /**
     * @brief 向量加法
     * @param other 另一个向量
     * @return Vector a + b的结果
     */
    Vector operator+(const Vector& other) const { return data + other.data; }

    /**
     * @brief 向量减法
     * @param other 另一个向量
     * @return Vector a - b的结果
     */
    Vector operator-(const Vector& other) const { return data - other.data; }

    /**
     * @brief 标量乘法（向量 × 标量）
     * @param scalar 标量值
     * @return Vector v × scalar的结果
     */
    Vector operator*(T scalar) const { return data * scalar; }

    /**
     * @brief 标量乘法（标量 × 向量）
     * @param scalar 标量值
     * @param v 向量
     * @return Vector scalar × v的结果
     */
    friend Vector operator*(T scalar, const Vector& v) { return scalar * v.data; }

    // ==================== 齐次坐标转换 ====================

    /**
     * @brief 齐次化
     * @details 将N维坐标转换为N+1维齐次坐标（最后一维=1）
     * @return Vector<T, N+1> 齐次坐标
     * 
     * @code
     * Vector3f v({1, 2, 3});
     * auto h = v.homogeneous();  // h = (1, 2, 3, 1)
     * @endcode
     */
    Vector<T, N + 1> homogeneous() const {
        Vector<T, N + 1> result;
        for (int i = 0; i < N; ++i) {
            result(i) = (*this)(i);
        }
        result(N) = T{1};
        return result;
    }

    /**
     * @brief 去齐次化（笛卡尔化）
     * @details 将N维齐次坐标转换为N-1维笛卡尔坐标（除以最后一维）
     * @return Vector<T, N-1> 笛卡尔坐标
     * @throws std::runtime_error 如果最后一维为0
     * 
     * @code
     * Vector4f h({1, 2, 3, 2});
     * auto v = h.dehomogeneous();  // v = (0.5, 1, 1.5)
     * @endcode
     */
    Vector<T, N - 1> dehomogeneous() const {
        T w = (*this)(N - 1);
        if (w == T{}) {
            throw std::runtime_error("Cannot dehomogeneous: w = 0");
        }
        Vector<T, N - 1> result;
        for (int i = 0; i < N - 1; ++i) {
            result(i) = (*this)(i) / w;
        }
        return result;
    }
};

// ==================== 类型别名 ====================

/**
 * @name 2D向量
 * @brief 二维向量类型
 * @{
 */

/** @brief 2D整型向量 */
using Vector2 = Vector<int, 2>;
/** @brief 2D浮点向量 */
using Vector2f = Vector<float, 2>;
/** @brief 2D双精度向量 */
using Vector2d = Vector<double, 2>;

// @}

/**
 * @name 3D向量
 * @brief 三维向量类型
 * @{
 */

/** @brief 3D整型向量 */
using Vector3 = Vector<int, 3>;
/** @brief 3D浮点向量 */
using Vector3f = Vector<float, 3>;
/** @brief 3D双精度向量 */
using Vector3d = Vector<double, 3>;

// @}

/**
 * @name 4D向量
 * @brief 四维向量类型（齐次坐标）
 * @{
 */

/** @brief 4D整型向量 */
using Vector4 = Vector<int, 4>;
/** @brief 4D浮点向量 */
using Vector4f = Vector<float, 4>;
/** @brief 4D双精度向量 */
using Vector4d = Vector<double, 4>;

// @}

// Matrix * Vector operator
#include "rasterizer/math/Matrix.hpp"

template <typename T, int Rows, int Cols>
Vector<T, Rows> operator*(const Matrix<T, Rows, Cols>& mat, const Vector<T, Cols>& vec) {
    Vector<T, Rows> result(T{});
    for (int i = 0; i < Rows; ++i) {
        T sum = T{};
        for (int j = 0; j < Cols; ++j) {
            sum += mat(i, j) * vec(j);
        }
        result(i) = sum;
    }
    return result;
}

}  // namespace rasterizer
