# 顶点插值顺序修复

## 日期
2026-03-27

## 问题描述

渲染时侧面靠近红色面的三角形出现颜色异常。颜色插值不正确，对角线处有明显的问题分界。

## 问题根因

### 1. 透视校正使用错误的深度值

**位置：** `Rasterizer.hpp` 第 92-94 行

```cpp
// 错误代码：
float w0 = alpha / v0.position.z();
float w1 = beta / v1.position.z();
float w2 = gamma / v2.position.z();
```

`v0.position.z()` 是屏幕空间深度，应该使用裁剪空间的 `w` 值进行透视校正。

---

### 2. 顶点排序与属性不对应

**问题：** `orientTriangle` 函数会调整顶点顺序（确保逆时针），但颜色插值仍使用原始的顶点顺序，导致重心坐标与顶点属性错位。

**原始代码：**
```cpp
TriangleHelper::orientTriangle(A, B, C);  // 可能交换 B 和 C
// 但 verts[0], verts[1], verts[2] 的顺序没变
```

---

## 修复内容

### 1. ScreenVertex 添加 clip_w

**文件：** `VertexOutput.hpp`

```cpp
struct ScreenVertex {
    Vector3f position;        // 屏幕坐标 (x, y, depth)
    Vector3f world_position;
    Vector3f normal;
    Vector2f texcoord;
    Color color;
    float clip_w;            // 新增：裁剪空间 w 值，用于透视校正插值
};
```

---

### 2. PrimitiveAssembly 存储 clip_w

**文件：** `PrimitiveAssembly.hpp`

```cpp
outs.push_back(ScreenVertex{
    screen_pos,
    vert.world_position,
    vert.normal,
    vert.texcoord,
    vert.color,
    vert.clip_position.w()});  // 新增
```

---

### 3. Rasterizer 修复顶点排序和透视校正

**文件：** `Rasterizer.hpp`

**修改 1：透视校正使用 clip_w**
```cpp
// 修复后：
float w0 = alpha / sortedVerts[0]->clip_w;
float w1 = beta / sortedVerts[1]->clip_w;
float w2 = gamma / sortedVerts[2]->clip_w;
```

**修改 2：通过坐标比较找到正确的顶点对应关系**
```cpp
// 重新排列 verts 数组以匹配调整后的 A, B, C 顺序
// 通过比较屏幕坐标找到对应的顶点
const ScreenVertex* sortedVerts[3] = {nullptr, nullptr, nullptr};
for (int i = 0; i < 3; ++i) {
    if (std::abs(verts[i]->position.x() - A.x()) < 1e-5 &&
        std::abs(verts[i]->position.y() - A.y()) < 1e-5) {
        sortedVerts[0] = verts[i];
    }
    else if (std::abs(verts[i]->position.x() - B.x()) < 1e-5 &&
             std::abs(verts[i]->position.y() - B.y()) < 1e-5) {
        sortedVerts[1] = verts[i];
    }
    else if (std::abs(verts[i]->position.x() - C.x()) < 1e-5 &&
             std::abs(verts[i]->position.y() - C.y()) < 1e-5) {
        sortedVerts[2] = verts[i];
    }
}
```

**修改 3：插值使用 sortedVerts**
```cpp
FragmentData fragment{
    lerp(sortedVerts[0]->world_position, sortedVerts[1]->world_position, sortedVerts[2]->world_position),
    lerp(sortedVerts[0]->normal, sortedVerts[1]->normal, sortedVerts[2]->normal),
    lerp(sortedVerts[0]->texcoord, sortedVerts[1]->texcoord, sortedVerts[2]->texcoord),
    lerp(sortedVerts[0]->color, sortedVerts[1]->color, sortedVerts[2]->color),
    depth,
    1.0f};
```

---

## 修复原理

### 透视校正插值

正确的透视校正插值需要：
1. 计算原始重心坐标 (alpha, beta, gamma)
2. 使用裁剪空间 w 值进行校正：`w_i = alpha_i / clip_w_i`
3. 归一化得到最终权重：`b_i = w_i / (w_0 + w_1 + w_2)`

### 顶点顺序同步

`orientTriangle` 函数会调整顶点顺序，但颜色属性数组没有同步调整。通过比较屏幕坐标，可以可靠地找到排序后每个顶点对应的原始属性。

---

## 相关文件

- `include/rasterizer/data/VertexOutput.hpp` - ScreenVertex 结构
- `include/rasterizer/render/PrimitiveAssembly.hpp` - 存储 clip_w
- `include/rasterizer/render/Rasterizer.hpp` - 插值逻辑
