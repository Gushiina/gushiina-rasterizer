# 🎮 软件光栅化渲染器 - 实现清单

> 按照数据流顺序排列，实现时从依赖最少的开始

***

## 数据流总览

```
Mesh → VertexShader → PrimitiveAssembly → Rasterizer → FragmentShader → Framebuffer
                        ↓
                  ClipSpace → NDC → ScreenSpace
```

***

## 实现顺序

### 阶段 1️⃣：基础设施

| # | 文件                        | 类型   | 依赖 | 说明     |
| - | ------------------------- | ---- | -- | ------ |
| 1 | `utils/RenderContext.hpp` | 工具类  | 无  | 渲染状态管理 |
| 2 | `data/VertexOutput.hpp`   | 数据结构 | 无  | 顶点输出结构 |
| 3 | `data/FragmentData.hpp`   | 数据结构 | 无  | 片段数据结构 |

***

### 阶段 2️⃣：顶点处理

| # | 文件                        | 类型  | 依赖                          | 说明        |
| - | ------------------------- | --- | --------------------------- | --------- |
| 4 | `render/VertexShader.hpp` | 渲染类 | RenderContext, VertexOutput | 顶点 MVP 变换 |

**VertexShader 待实现**:

- [ ] `process(position, normal, texcoord, color, context)` - 主入口
- [ ] MVP 变换
- [ ] 法线变换（Normal Matrix）
- [ ] 深度值计算

***

### 阶段 3️⃣：图元装配

| # | 文件                             | 类型  | 依赖                     | 说明           |
| - | ------------------------------ | --- | ---------------------- | ------------ |
| 5 | `render/PrimitiveAssembly.hpp` | 渲染类 | VertexOutput, Viewport | 裁剪、透视除法、视口变换 |

**PrimitiveAssembly 待实现**:

- [ ] `assembleTriangle(v0, v1, v2, context)`
- [ ] 透视除法（裁剪坐标 → NDC 坐标）
- [ ] 背面剔除
- [ ] 视口变换（NDC → 屏幕坐标）

***

### 阶段 4️⃣：光栅化

| # | 文件                      | 类型  | 依赖                         | 说明      |
| - | ----------------------- | --- | -------------------------- | ------- |
| 6 | `render/Rasterizer.hpp` | 渲染类 | FragmentData, ScreenVertex | 图元遍历与插值 |

**Rasterizer 待实现**:

- [ ] `rasterizeTriangle(v0, v1, v2, callback)`
- [ ] 计算三角形包围盒
- [ ] 遍历包围盒内像素
- [ ] 计算重心坐标
- [ ] 判断像素是否在三角形内
- [ ] 插值顶点属性

***

### 阶段 5️⃣：片段着色

| # | 文件                          | 类型  | 依赖                          | 说明     |
| - | --------------------------- | --- | --------------------------- | ------ |
| 7 | `render/FragmentShader.hpp` | 渲染类 | FragmentData, RenderContext | 像素着色计算 |

**FragmentShader 待实现**:

- [ ] `shade(fragment, context)` - 主入口
- [ ] `shadeFlat()` - 平面着色
- [ ] `shadeGouraud()` - Gouraud 着色
- [ ] `shadePhong()` - Phong 光照

***

### 阶段 6️⃣：渲染管线

| # | 文件                    | 类型  | 依赖     | 说明     |
| - | --------------------- | --- | ------ | ------ |
| 8 | `render/Pipeline.hpp` | 渲染类 | 所有渲染组件 | 协调渲染流程 |

**Pipeline 待实现**:

- [ ] `setContext()`, `setFramebuffer()` - 依赖注入
- [ ] `begin()`, `end()`, `clear()` - 生命周期管理
- [ ] `drawMesh(mesh)` - 遍历网格，调用各阶段
- [ ] `processTriangle()` - 内部三角形处理

***

## 文件依赖图

```
utils/RenderContext.hpp          data/VertexOutput.hpp
         │                                │
         ▼                                ▼
render/VertexShader.hpp ────► render/PrimitiveAssembly.hpp
                                          │
                                          ▼
                            render/Rasterizer.hpp
                                          │
                                          ▼
                            render/FragmentShader.hpp
                                          │
                                          ▼
                            buffer/Framebuffer.hpp
```

***

## 已完成 ✅

| 文件                       | 状态    |
| ------------------------ | ----- |
| `buffer/Framebuffer.hpp` | ✅ 已实现 |
| `core/Mesh.hpp`          | ✅ 已实现 |
| `math/Transform.hpp`     | ✅ 已实现 |
| `core/Color.hpp`         | ✅ 已实现 |
| `math/Vector.hpp`        | ✅ 已实现 |
| `math/Matrix.hpp`        | ✅ 已实现 |
| `math/Viewport.hpp`      | ✅ 已实现 |

***

## 建议实现顺序

```
1. RenderContext          ← 最基础的状态容器
2. VertexOutput           ← 纯数据结构
3. FragmentData           ← 纯数据结构

4. VertexShader           ← 第一个处理阶段
5. PrimitiveAssembly      ← 依赖 VertexShader 输出

6. Rasterizer             ← 核心光栅化
7. FragmentShader         ← 依赖插值数据

8. Pipeline               ← 最后实现，协调所有组件
```

***

## 测试建议

每实现一个类，建议：

1. 先写简单的单元测试
2. 用简单的三角形数据验证
3. 逐步集成到 Pipeline

```cpp
// 最小测试流程
Pipeline pipeline;
pipeline.setContext(context);
pipeline.setFramebuffer(framebuffer);
pipeline.begin();
pipeline.drawMesh(test_mesh);  // 一个简单的三角形
pipeline.end();
```

