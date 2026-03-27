# 重心坐标插值修复

## 日期
2026-03-27

## 问题描述

渲染时侧面的三角形颜色插值不正确，靠近顶面的那块三角形产生了错误的插值结果。

## 问题现象

- 侧面三角形颜色插值"一半对了一半错"
- 原本应该与顶面共用的边显示为错误颜色
- 顶面和底面（纯色）渲染正确，但侧面插值异常

## 问题根因

### 错误的重心坐标计算

**文件：** `math/TriangleHelper.hpp`

**原代码：**
```cpp
static auto barycentric(float e_ab, float e_bc, float e_ca, float area) {
    float gamma = e_ab / area;
    float beta = e_bc / area;
    float alpha = 1.0f - beta - gamma;
    return std::make_tuple(alpha, beta, gamma);
}
```

### 边函数的几何意义

对于三角形 ABC 和点 P：
- `e_ab = cross(B-A, P-A)` = 2 × 三角形 PAB 的有向面积
- `e_bc = cross(C-B, P-B)` = 2 × 三角形 PBC 的有向面积
- `e_ca = cross(A-C, P-C)` = 2 × 三角形 PCA 的有向面积

### 重心坐标的几何定义

对于三角形 ABC 上的点 P，重心坐标定义为：
- `alpha` = 顶点 A 的权重 = area(PBC) / area(ABC)
- `beta` = 顶点 B 的权重 = area(PCA) / area(ABC)
- `gamma` = 顶点 C 的权重 = area(PAB) / area(ABC)

### 对应关系

| 面积 | 对应顶点 | 原代码 | 正确 |
|------|----------|--------|------|
| area(PBC) | A | e_bc/area | e_bc/area |
| area(PCA) | B | e_ca/area | e_ca/area |
| area(PAB) | C | e_ab/area | e_ab/area |

### 错误分析

原代码的错误：
```cpp
gamma = e_ab / area;  // 错误！e_ab 是 PAB，应该对应顶点 C
beta = e_bc / area;   // 错误！e_bc 是 PBC，应该对应顶点 A
alpha = 1 - beta - gamma;  // 错误！应该直接计算 e_ca/area
```

这导致：
- 当 `alpha=1`（P 在 A 点）时，实际颜色用的是 B 的颜色
- 当 `beta=1`（P 在 B 点）时，实际颜色用的是 C 的颜色
- 当 `gamma=1`（P 在 C 点）时，实际颜色用的是 A 的颜色

颜色完全错位！

## 修复内容

**文件：** `include/rasterizer/math/TriangleHelper.hpp`

```cpp
static auto barycentric(float e_ab, float e_bc, float e_ca, float area) {
    float alpha = e_bc / area;  // 顶点 A 的权重 = PBC / ABC
    float beta = e_ca / area;   // 顶点 B 的权重 = PCA / ABC
    float gamma = e_ab / area;  // 顶点 C 的权重 = PAB / ABC
    return std::make_tuple(alpha, beta, gamma);
}
```

## 修复原理

正确的重心坐标计算：
- `alpha` = `e_bc / area`（PBC 面积 / ABC 面积）
- `beta` = `e_ca / area`（PCA 面积 / ABC 面积）
- `gamma` = `e_ab / area`（PAB 面积 / ABC 面积）

这样当 P 在顶点 A 时，`alpha=1, beta=0, gamma=0`，颜色正确使用 A 的颜色。

## 相关文件

- `include/rasterizer/math/TriangleHelper.hpp` - 重心坐标计算
- `include/rasterizer/render/Rasterizer.hpp` - 光栅化插值逻辑

## 验证方法

使用顶点颜色测试：
- 顶面 4 个顶点 (y=1)：红色
- 底面 4 个顶点 (y=-1)：绿色

修复后：
- 纯色面（顶面、底面）渲染正确（颜色一致）
- 侧面插值正确（从红到绿的平滑过渡）
