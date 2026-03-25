# 🎮 软件光栅化渲染器 - 架构设计

> **注意**: 本文档只包含类结构和接口定义，算法实现由学习者自行完成。

---

## 1. 文件组织

```
include/rasterizer/
├── utils/                    # ===== 工具类 =====
│   └── RenderContext.hpp     # 渲染上下文，状态管理
├── data/                     # ===== 数据结构 =====
│   ├── VertexOutput.hpp      # 顶点着色器输出
│   └── FragmentData.hpp      # 片段数据结构
├── render/                   # ===== 渲染管线 =====
│   ├── Pipeline.hpp          # 渲染管线协调者
│   ├── VertexShader.hpp      # 顶点着色器
│   ├── PrimitiveAssembly.hpp # 图元装配器
│   ├── Rasterizer.hpp        # 光栅化器
│   └── FragmentShader.hpp    # 片段着色器
├── buffer/                   # ===== 缓冲区 =====
│   └── Framebuffer.hpp       # 帧缓冲
├── core/                     # ===== 核心模块 =====
│   ├── Mesh.hpp              # 网格数据
│   ├── Color.hpp             # 颜色
│   └── ...
├── math/                     # ===== 数学库 =====
│   ├── Vector.hpp
│   ├── Matrix.hpp
│   ├── Transform.hpp
│   └── Viewport.hpp
└── core/
    └── ...
```

---

## 2. 类图 (Class Diagram)

```mermaid
classDiagram
    direction TB
    
    %% ==================== 数据结构 ====================
    class VertexOutput {
        +Vector4f clip_position
        +Vector3f world_position
        +Vector3f normal
        +Vector2f texcoord
        +Color color
        +float depth
    }
    
    class FragmentData {
        +Vector3f position
        +Vector3f normal
        +Vector2f texcoord
        +Color color
        +float depth
        +float alpha
    }
    
    class ScreenVertex {
        +Vector3f position
        +Vector3f world_position
        +Vector3f normal
        +Vector2f texcoord
        +Color color
    }
    
    class Viewport {
        +int x
        +int y
        +int width
        +int height
        +float min_depth
        +float max_depth
    }
    
    %% ==================== 工具类 ====================
    class RenderContext {
        +Matrix4f model
        +Matrix4f view
        +Matrix4f projection
        +Matrix4f mvp
        +Viewport viewport
        +Color clear_color
        +bool depth_test_enabled
        +bool depth_write_enabled
        +Color ambient_color
        +Color diffuse_color
        +Color specular_color
        +Vector3f light_position
        +Color light_color
        +float shininess
        +setModel()
        +setView()
        +setProjection()
        +setViewport()
        +setLightPosition()
        +updateMVP()
    }
    
    %% ==================== 渲染管线 ====================
    class Pipeline {
        -RenderContext* context_
        -Framebuffer* framebuffer_
        +setContext()
        +setFramebuffer()
        +begin()
        +drawMesh(mesh)
        +end()
        +clear()
        -processTriangle()
    }
    
    class VertexShader {
        +process(position, normal, texcoord, color, context) VertexOutput
        +process(position, context) VertexOutput
    }
    
    class PrimitiveAssembly {
        +assembleTriangle(v0, v1, v2, context) vector~ScreenVertex~
    }
    
    class Rasterizer {
        +FragmentCallback
        +rasterizeTriangle(v0, v1, v2, callback)
    }
    
    class FragmentShader {
        +ShadeMode shade_mode
        +setShadeMode()
        +shade(fragment, context) Color
        +shadeFlat()
        +shadeGouraud()
        +shadePhong()
    }
    
    %% ==================== 缓冲区 ====================
    class Framebuffer {
        -int width_
        -int height_
        -vector~Color~ color_buf_
        -vector~float~ depth_buf_
        +Framebuffer(w, h)
        +clear()
        +writePixel(x, y, color)
        +readPixel(x, y) Color
        +writeDepth(x, y, depth)
        +readDepth(x, y) float
        +testDepth(x, y, depth) bool
        +getColorBuffer()
        +getDepthBuffer()
    }
    
    %% ==================== 关系 ====================
    Pipeline --> RenderContext : uses
    Pipeline --> Framebuffer : renders to
    Pipeline --> VertexShader : invokes
    Pipeline --> PrimitiveAssembly : invokes
    Pipeline --> Rasterizer : invokes
    Pipeline --> FragmentShader : invokes
    
    VertexShader --> RenderContext : reads state
    PrimitiveAssembly --> RenderContext : reads viewport
    Rasterizer ..> FragmentCallback : uses
    
    VertexOutput --> ScreenVertex : transforms to
    ScreenVertex --> FragmentData : interpolates to
```

---

## 3. 数据流图 (Data Flow)

```mermaid
flowchart TB
    subgraph Input["📥 输入"]
        OBJ[Mesh] --> PARSE[解析]
        PARSE --> VERTICES[顶点列表]
    end
    
    subgraph VertexProcessing["🔷 顶点处理"]
        VERTICES --> VS[VertexShader]
        VS --> VO[VertexOutput]
    end
    
    subgraph PrimitiveStage["🔶 图元装配"]
        VO --> PA[PrimitiveAssembly]
        PA --> SV[ScreenVertex]
    end
    
    subgraph Rasterization["🔷 光栅化"]
        SV --> RAST[Rasterizer]
        RAST --> FD[FragmentData]
    end
    
    subgraph FragmentProcessing["🔶 片段处理"]
        FD --> FS[FragmentShader]
        FS --> COLOR[Color]
    end
    
    subgraph Output["📤 输出"]
        COLOR --> FB[Framebuffer]
        FB --> DISPLAY[屏幕]
    end
```

---

## 4. 模块依赖图

```mermaid
flowchart LR
    subgraph APP["Application"]
    end
    
    subgraph RENDER["render/"]
        PIPELINE[Pipeline]
        VS[VertexShader]
        PA[PrimitiveAssembly]
        RASTER[Rasterizer]
        FS[FragmentShader]
    end
    
    subgraph UTILS["utils/"]
        CTX[RenderContext]
    end
    
    subgraph DATA["data/"]
        VO[VertexOutput]
        FD[FragmentData]
        SV[ScreenVertex]
    end
    
    subgraph BUFFER["buffer/"]
        FB[Framebuffer]
    end
    
    subgraph CORE["core/"]
        MESH[Mesh]
        COLOR[Color]
    end
    
    subgraph MATH["math/"]
        MAT[Matrix]
        VEC[Vector]
        VP[Viewport]
    end
    
    APP --> PIPELINE
    PIPELINE --> CTX
    PIPELINE --> FB
    PIPELINE --> VS
    PIPELINE --> PA
    PIPELINE --> RASTER
    PIPELINE --> FS
    
    VS --> CTX
    VS --> VO
    PA --> CTX
    PA --> VP
    
    RASTER ..> FD
    FS --> FD
    
    VS --> MAT
    PA --> MAT
    PA --> VEC
    
    style APP fill:#ffcdd2
    style RENDER fill:#c8e6c9
    style UTILS fill:#bbdefb
    style DATA fill:#ffe0b2
    style BUFFER fill:#d1c4e9
    style CORE fill:#fff9c4
    style MATH fill:#b2dfdb
```

---

## 5. 接口定义

### 5.1 VertexShader

```cpp
class VertexShader {
public:
    static VertexOutput process(
        const Vector3f& position,      // 顶点位置（模型空间）
        const Vector3f& normal,        // 顶点法线
        const Vector2f& texcoord,      // 纹理坐标
        const Color& color,            // 顶点颜色
        const RenderContext& context   // 渲染上下文
    );
};
```

**TODO 列表**:
- [ ] MVP 变换
- [ ] 法线变换（Normal Matrix）
- [ ] 深度值计算

---

### 5.2 PrimitiveAssembly

```cpp
class PrimitiveAssembly {
public:
    static std::vector<ScreenVertex> assembleTriangle(
        const VertexOutput& v0,
        const VertexOutput& v1,
        const VertexOutput& v2,
        const RenderContext& context
    );
};
```

**TODO 列表**:
- [ ] 透视除法（裁剪坐标 → NDC 坐标）
- [ ] 视锥体裁剪
- [ ] 背面剔除
- [ ] 视口变换（NDC → 屏幕坐标）

---

### 5.3 Rasterizer

```cpp
class Rasterizer {
public:
    using FragmentCallback = std::function<void(int x, int y, const FragmentData& fragment)>;
    
    static void rasterizeTriangle(
        const ScreenVertex& v0,
        const ScreenVertex& v1,
        const ScreenVertex& v2,
        FragmentCallback callback
    );
};
```

**TODO 列表**:
- [ ] 计算三角形包围盒
- [ ] 遍历包围盒内像素
- [ ] 计算重心坐标
- [ ] 判断像素是否在三角形内
- [ ] 插值顶点属性

---

### 5.4 FragmentShader

```cpp
class FragmentShader {
public:
    enum class ShadeMode { Flat, Gouraud, Phong };
    static ShadeMode shade_mode;
    
    static Color shade(const FragmentData& fragment, const RenderContext& context);
    static Color shadeFlat(const FragmentData& fragment, const RenderContext& context);
    static Color shadeGouraud(const FragmentData& fragment, const RenderContext& context);
    static Color shadePhong(const FragmentData& fragment, const RenderContext& context);
};
```

**TODO 列表**:
- [ ] Flat 着色：直接使用顶点颜色
- [ ] Gouraud 着色：使用顶点光照结果
- [ ] Phong 着色：逐像素光照计算

---

### 5.5 Pipeline

```cpp
class Pipeline {
public:
    void setContext(RenderContext& context);
    void setFramebuffer(Framebuffer& framebuffer);
    void begin();
    void drawMesh(const Mesh& mesh);
    void end();
    void clear();
};
```

---

## 6. 设计原则

| 原则 | 说明 |
|------|------|
| **单一职责** | 每个类只负责一件事 |
| **依赖注入** | Pipeline 通过 setter 接收依赖 |
| **松耦合** | 模块间通过 RenderContext 通信 |
| **数据流单向** | Mesh → VS → PA → Rasterizer → FS → FB |

---

## 7. 下一步

- [x] 1. 实现 RenderContext.hpp ✅
- [x] 2. 实现 Framebuffer.hpp ✅
- [x] 3. 实现 VertexShader.hpp（完成 TODO）
- [ ] 4. 实现 PrimitiveAssembly.hpp（完成 TODO）
- [ ] 5. 实现 Rasterizer.hpp（完成 TODO）
- [ ] 6. 实现 FragmentShader.hpp（完成 TODO）
- [ ] 7. 实现 Pipeline.hpp
