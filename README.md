# Software Rasterizer - 软件光栅化渲染器

<div align="center">

[![C++](https://img.shields.io/badge/C++-17-blue.svg?style=flat-square)](https://en.cppreference.com/)
[![Build](https://img.shields.io/badge/Build-CMake-orange.svg?style=flat-square)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-green.svg?style=flat-square)](LICENSE)

**一个从零开始构建的软件光栅化渲染器，用于深入学习图形学底层原理**

</div>

---

## 📖 项目介绍

这是一个**软件光栅化渲染器**，通过亲手实现从顶点坐标到屏幕像素的完整渲染管线，深入理解现代GPU渲染的底层原理。开发周期所用半个月，作为一次从零开始C++的尝试。

### 🎯 项目目标

- ✨ **深入理解渲染管线** - 从顶点着色器到片段着色器的完整数据流
- ✨ **掌握核心图形学算法** - 透视除法、裁剪、光栅化、深度测试等
- ✨ **学习数学库实现** - 向量、矩阵等数学工具
- ✨ **理解图形学中的插值技术** - 重心坐标、透视校正插值

### 💼 定位

本项目重点展示：
- 扎实的图形学理论基础
- 从零构建复杂系统的工程能力
- 对渲染管线每个环节的深入理解
- 独立解决问题和调试的能力

### ⚠️ 技术说明

- **数学库**：独立实现（Vector、Matrix、Transform）
- **渲染Pipeline**：参考图形学原理，在AI辅助下主动完成，完成了基本的职责类后，pipeline和gui部分使用了AI agent模式完成
- **GUI系统**：基于ImGui库实现

---

## 🏗️ 项目架构

```
Software Rasterizer
├── 核心渲染管线 (Pipeline)
│   ├── VertexShader         - 顶点着色器 (MVP变换、法线变换)
│   ├── PrimitiveAssembly    - 图元组装 (裁剪、背面剔除)
│   ├── Rasterizer          - 光栅化 (重心坐标插值)
│   └── FragmentShader      - 片段着色器 (Phong光照、调试模式)
│
├── 数学库 (Math)
│   ├── Vector.hpp           - 向量/矩阵数学库
│   ├── Matrix.hpp           - 矩阵运算 (乘法、转置、逆矩阵)
│   └── Transform.hpp        - 变换矩阵 (Model/View/Projection)
│
├── 渲染上下文 (RenderContext)
│   └── 管理渲染状态、灯光参数、相机信息等
│
├── 数据结构 (Data)
│   ├── VertexOutput         - 顶点着色器输出
│   ├── ScreenVertex         - 屏幕空间顶点
│   └── FragmentData         - 片段着色器输入
│
├── 帧缓冲 (Framebuffer)
│   └── 颜色缓冲、深度缓冲
│
└── 图形界面 (GUI)
    ├── ImGui集成            - 实时参数调节
    └── 控制面板             - 着色模式、灯光参数、模型选择
```

### 📊 渲染管线数据流

```
OBJ模型文件
    ↓
Mesh加载 (顶点、索引、UV、法线)
    ↓
VertexShader (顶点着色器)
    ├─ Model Matrix Transform (模型变换)
    ├─ View Matrix Transform (视图变换)
    ├─ Projection Matrix Transform (投影变换)
    └─ 法线变换 & 深度计算
    ↓
PrimitiveAssembly (图元组装)
    ├─ 透视除法 (Perspective Division)
    ├─ 视锥裁剪 (Frustum Culling)
    └─ 背面剔除 (Backface Culling)
    ↓
Rasterizer (光栅化)
    ├─ 视口变换 (Viewport Transform)
    ├─ 扫描线算法 (Scanline)
    └─ 重心坐标插值 (Barycentric Interpolation)
    ↓
FragmentShader (片段着色器)
    ├─ Flat Shading (平面着色)
    ├─ Phong Shading (Phong光照)
    ├─ Debug Mode (法线调试)
    ├─ Depth Debug (深度图调试)
    └─ Gradient (渐变插值调试)
    ↓
Framebuffer (帧缓冲)
    ├─ 深度测试 (Depth Test)
    └─ 颜色输出
    ↓
屏幕输出
```

---

## 🔬 核心技术实现

### 1️⃣ MVP矩阵变换

```cpp
Matrix4f model = Transform::translate(pos) * Transform::rotate(rotation);
Matrix4f view = Transform::lookAt(cameraPos, targetPos);
Matrix4f projection = Transform::perspective(fov, aspectRatio, near, far);
Matrix4f mvp = projection * view * model;
```

### 2️⃣ 透视校正插值

**问题**：屏幕空间线性插值会导致透视失真

**解决方案**：使用`1/w`作为插值权重

```cpp
float depth = 1.0f / (b0/w0 + b1/w1 + b2/w2);  // 透视校正
Vector3f interpolated = (b0 * v0 / w0 + b1 * v1 / w1 + b2 * v2 / w2) / depth;
```

### 3️⃣ 背面剔除

```cpp
float area = (v1.x - v0.x) * (v2.y - v0.y) - (v2.x - v0.x) * (v1.y - v0.y);
bool isFrontFace = area > 0;  // 逆时针为正面
```

### 4️⃣ 深度测试

```cpp
if (fragment.depth < framebuffer.getDepth(x, y)) {
    framebuffer.setPixel(x, y, fragment.color, fragment.depth);
}
```

### 5️⃣ Phong光照模型

```cpp
Color ambient = kd * Ia * ambient_strength;
Color diffuse = kd * Id * max(0, N·L);
Color specular = ks * Is * pow(max(0, R·V), shininess);
Color result = ambient + diffuse + specular;
```

---

## 🎨 功能特性

### ✅ 已实现功能

| 功能 | 说明 |
|------|------|
| **OBJ模型加载** | 支持加载标准OBJ格式模型 |
| **多模型支持** | 动态扫描模型文件夹 |
| **相机控制** | WASD旋转相机视角 |
| **多种着色模式** | Flat、Phong、Debug、Depth Debug、Gradient |
| **背面剔除** | 可开关的背面剔除 |
| **深度测试** | 可开关的深度测试 |
| **Phong光照** | 环境光+漫反射+高光 |
| **实时参数调节** | ImGui控制面板 |

### 🖥️ 着色模式

1. **Flat** - 平面着色，使用顶点颜色
2. **Phong** - 完整Phong光照模型
3. **Debug** - 法线方向着色，用于观察模型面
4. **Depth Debug** - 黑白深度图，观察深度分布
5. **Gradient** - 红绿渐变，观察插值效果

---

## 🛠️ 技术栈

### 编程语言
- **C++17** - 面向对象编程

### 构建工具
- **CMake** - 跨平台构建系统
- **vcpkg** - 依赖管理

### 第三方库
- **GLFW** - 窗口管理和输入处理
- **ImGui** - 实时GUI控制面板
- **OpenGL** - 仅用于显示渲染结果

---

## 📦 依赖安装

### 环境要求
- Windows 10/11
- Visual Studio 2022
- CMake 3.16+
- vcpkg

### 安装步骤

#### 1. 安装vcpkg

```powershell
# 克隆vcpkg到本地目录（例如 C:\vcpkg）
git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg
.\bootstrap-vcpkg.bat
```

#### 2. 集成vcpkg到Visual Studio

```powershell
vcpkg integrate install
```

#### 3. 项目构建（静态链接）

```powershell
# 进入项目目录
cd path\to\rasterizer

# 创建构建目录
Remove-Item -Path build -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Path build | Out-Null
cd build

# 配置CMake（使用静态triplet）
cmake .. -G "Visual Studio 17 2022" -A x64 `
    -DCMAKE_TOOLCHAIN_FILE="C:/vcpkg/scripts/buildsystems/vcpkg.cmake" `
    -DVCPKG_TARGET_TRIPLET="x64-windows-static"

# 编译
cmake --build . --config Release

# 运行
cd ..
.\bin\Release\rasterizer.exe
```

### 快速使用（发布版本）

如果只想使用已编译好的程序：
1. 进入 `release/v1.0` 目录
2. 双击 `rasterizer.exe`
3. 无需安装任何依赖

### ⚠️ 常见问题

**Q: vcpkg安装失败？**
```powershell
# 更新vcpkg
cd C:\vcpkg
git pull

# 重新安装
vcpkg install glfw3:x64-windows --recurse
```

**Q: CMake找不到vcpkg？**
检查`CMAKE_TOOLCHAIN_FILE`路径是否正确，路径中不要有空格。

**Q: 缺少dll？**
确保`vcpkg_installed/x64-windows/bin/glfw3.dll`复制到可执行文件目录。

---

## 🎮 使用说明

### 运行时

1. **分辨率选择** - 启动时弹出窗口选择渲染分辨率
2. **模型加载** - 从下拉列表选择模型
3. **相机控制**
   - `W/S` - 上下旋转
   - `A/D` - 左右旋转
   - `+/-` - 调整灵敏度
4. **ESC** - 退出程序

### 调试功能

1. **着色模式切换** - 使用ImGui面板实时切换
2. **背面剔除开关** - 观察剔除效果
3. **深度测试开关** - 观察深度测试效果
4. **参数实时调节** - 灯光、颜色等参数

---

## 📚 学习历程

### 第一阶段：数学库实现
- 向量运算（加减乘除、点积、叉积、归一化）
- 矩阵运算（乘法、转置、逆矩阵）
- 变换矩阵（平移、旋转、缩放、正交投影、透视投影）

### 第二阶段：渲染管线核心
- 顶点着色器（MVP变换）
- 图元组装（透视除法、裁剪）
- 光栅化（扫描线、重心坐标）
- 片段着色器（颜色计算）

### 第三阶段：优化与调试
- 背面剔除算法
- 透视校正插值
- 深度测试
- 多种调试着色模式

### 第四阶段：工程化
- ImGui控制面板集成
- 动态模型加载
- 实时参数调节
- 错误处理和日志

---

## 🔍 调试技巧

### 使用Depth Debug模式
观察深度值分布，检查深度缓冲是否正常工作

### 使用Gradient模式
验证透视校正插值是否正确，颜色应该平滑过渡

### 使用Debug模式
观察模型法线方向，检测面剔除是否正确

---

## 📝 技术亮点（面试重点）

### ✨ 亲手实现核心算法
- 完全手写的数学库（Vector、Matrix、Transform）
- 从零理解渲染管线每个环节
- 理解GPU工作原理

### ✨ 解决的技术难点
1. **透视校正插值** - 理解为何不能用线性插值
2. **背面剔除** - 屏幕空间剔除方法
3. **深度缓冲** - Z-buffer原理和实现
4. **MVP变换** - 模型到屏幕的完整变换链

---


## 📄 许可证

本项目仅供学习和参考。

---

## 🙏 致谢

- 感谢各类图形学教程的作者
- 感谢开源社区提供的工具和库
- 感谢AI辅助编程工具的帮助
- **[GLFW](https://www.glfw.org/)** - 优秀的窗口管理和输入处理库，采用 zlib/libpng 许可证
- **[Dear ImGui](https://github.com/ocornut/imgui)** - 强大的即时模式GUI库，采用 MIT 许可证

---

## 📄 第三方许可证

本项目使用了以下第三方库：

| 库 | 许可证 | 许可证文件 |
|-----|--------|-----------|
| GLFW | zlib/libpng | `third_party/glfw/COPYING` |
| Dear ImGui | MIT | `third_party/imgui/LICENSE.txt` |

详细许可证内容请参阅 `third_party/` 目录。

---

**本项目仅供学习和参考。**
