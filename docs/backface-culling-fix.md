# 背面剔除逻辑修复

## 日期
2026-03-27

## 问题描述

渲染结果显示渲染的是立方体内侧（背面），而外侧（正面）不渲染。这说明背面剔除逻辑判定错误。

## 问题根因

**错误的理论：**
之前认为在 Y-向下 的屏幕坐标系中，`area > 0` 是正面，应该保留。

**正确的理论：**
在 Y-向下 的屏幕坐标系中：
- **逆时针绕序（CCW）** → **负面积** → 正面朝向我们 → **保留**
- **顺时针绕序（CW）** → **正面积** → 背面朝向相机 → **剔除**

## 修复内容

**文件：** `include/rasterizer/render/PrimitiveAssembly.hpp`

**修改位置：** `backfaceCull` 函数

```cpp
// 修复前（错误）：
return area > 0;

// 修复后（正确）：
return area < 0;
```

## 算法原理

### 屏幕坐标系
```
原点：左上角
X轴：向右
Y轴：向下
相机看向：-Z 轴
```

### 有向面积计算
```cpp
area = (v1.x - v0.x) * (v2.y - v0.y) - (v2.x - v0.x) * (v1.y - v0.y)
```

这是 2D 叉积的几何意义，计算三角形有向面积。

### 绕序与面积符号的关系

在 Y-向下 的屏幕坐标系中：
| 绕序 | 面积符号 | 朝向 | 处理 |
|------|----------|------|------|
| 逆时针 (CCW) | 负 (< 0) | 正面朝向相机 | 保留 |
| 顺时针 (CW) | 正 (> 0) | 背面朝向相机 | 剔除 |

### 几何解释

```
        Y
        ↓
        |
        |     v1
        |    /  \
        |   /    \
        |  v0----v2
        |
        +----------------→ X
```

逆时针绕序的三角形，其法线朝向观察者（-Z方向），所以是正面。

## 完整的背面剔除函数

```cpp
/**
 * @brief 背面剔除
 * @param v0, v1, v2 屏幕空间顶点
 * @return true 正面，保留
 * @return false 背面，剔除
 *
 * @note 算法：屏幕空间有向面积法
 * @note 屏幕坐标系：原点左上角，X向右，Y向下，摄像机看向-Z
 *
 * @note 原理：
 *       使用 2D 叉积（只保留 Z 分量）计算三角形有向面积
 *       area = (v1.x - v0.x) * (v2.y - v0.y) - (v2.x - v0.x) * (v1.y - v0.y)
 *
 *       在 Y-向下 的屏幕坐标系中：
 *       - 逆时针绕序（CCW，从相机视角看）→ 负面积
 *       - 顺时针绕序（CW，从相机视角看）→ 正面积
 *
 *       相机看向 -Z，逆时针绕序的三角形正面朝向我们
 *       所以：area < 0 是正面（保留），area > 0 是背面（剔除）
 */
static bool backfaceCull(
    const ScreenVertex& v0,
    const ScreenVertex& v1,
    const ScreenVertex& v2) {
    float area = (v1.position.x() - v0.position.x()) * (v2.position.y() - v0.position.y()) -
                 (v2.position.x() - v0.position.x()) * (v1.position.y() - v0.position.y());
    return area < 0;
}
```

## 关键点总结

1. **坐标系决定符号**：Y-向下 vs Y-向上 会影响正负面积的含义
2. **相机看向 -Z**：这决定了逆时针是正面
3. **验证方法**：用调试模式观察正反面颜色分布是否符合预期

## 相关文件

- `include/rasterizer/render/PrimitiveAssembly.hpp` - 背面剔除实现
