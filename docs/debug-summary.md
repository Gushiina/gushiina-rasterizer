# 软件光栅化器调试总结

## 日期
2026-03-27

## 项目描述
C++ 软件光栅化渲染器，用于渲染立方体模型。当前问题：立方体面渲染不正确，可能存在法线计算、光照计算和坐标变换问题。

---

## 已修复的问题

### 1. 视口 Y 轴变换修复

**问题描述：**
原始代码使用 `(ndc.y() + 1.0f) * height / 2` 进行屏幕 Y 坐标转换，导致：
- 上下翻转错误
- 背面剔除判定与视口变换不匹配

**修复内容：**
`include/rasterizer/render/PrimitiveAssembly.hpp` 第 126 行：

```cpp
// 错误代码（已修复）：
// float screen_y = ((ndc.y() + 1.0f) * context.viewport.height / 2.0f) + ...;

// 正确代码（OpenGL 风格）：
float screen_y = ((1.0f - ndc.y()) * context.viewport.height / 2.0f) + static_cast<float>(context.viewport.y);
```

**说明：**
- NDC Y ∈ [-1, 1]，屏幕 Y ∈ [0, height]
- OpenGL 屏幕坐标系：Y 向下为正，原点在左上角
- 正确映射：(1 - ndc_y) * height / 2

---

### 2. 背面剔除逻辑同步修复

**问题描述：**
当视口变换使用 `1 - ndc.y()` 后，屏幕坐标系变成 **Y 向下为正**，原来 `area < 0` 的正面判定需要反转。

**修复内容：**
`include/rasterizer/render/PrimitiveAssembly.hpp` 第 94 行：

```cpp
// 修复前：
return area < 0;

// 修复后：
return area > 0;
```

**说明：**
- 屏幕空间：x 向右，y 向下，摄像机看向 -Z
- 逆时针绕序 → 叉乘结果朝向摄像机(-Z) → 在 Y 向下坐标系中为正面积
- 所以 `area > 0` 是正面（保留），`area < 0` 是背面（剔除）

---

### 3. Phong 着色器修复

**修复内容：**
`include/rasterizer/render/FragmentShader.hpp`：

```cpp
// 完整 Phong 模型：环境光 + 漫反射 + 高光
Vector3f Ia = context.ambient_color.value * (1.0f / 255.0f);
Vector3f ambient = kd.diagonal() * Ia * ambient_strength;
Vector3f diffuse = kd.diagonal() * Id * diff;
Vector3f specular = Is * spec;
```

---

## 当前功能

### 相机控制
- **W/S/A/D**：环绕旋转相机（连续旋转）
- **+/-**：调节旋转灵敏度（0.001 ~ 0.2）

### 顶点颜色
- 上方 4 个顶点 (y=1)：红色
- 下方 4 个顶点 (y=-1)：绿色

---

## 关键文件修改记录

| 文件 | 修改内容 |
|------|----------|
| `include/rasterizer/render/PrimitiveAssembly.hpp` | 视口 Y 变换公式、背面剔除逻辑 |
| `include/rasterizer/render/FragmentShader.hpp` | Phong 着色器完整实现 |
| `include/rasterizer/core/GLFW.hpp` | 滚轮接口（预留） |
| `src/main.cpp` | 环绕相机控制、顶点颜色设置 |
| `src/render/Pipeline.cpp` | 顶点颜色根据 Y 坐标设置 |

---

## 构建和运行

```bash
# 构建
cd D:\workplace\rasterizer\buildcmake
cmake --build . --config Release

# 运行
cd D:\workplace\rasterizer
./bin/Release/rasterizer.exe
```

---

## 仍需关注的问题

1. **Y 轴渲染范围**：当前可能仍是 [78, 221] 而非 [0, 300]
2. **光照效果**：需实际运行验证 Phong 着色效果
3. **三角形分割感**：需验证面内是否还有视觉异常

---

## 分支
- `fix/normal-matrix-and-shading`

## 模型
- `models/cube/cube_triangle.obj`（12 个三角形，单元立方体）
- 窗口：400 x 300
