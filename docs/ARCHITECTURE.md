# GFP-Dreamsky Architecture

## Principles

- **Layered, not monolithic.** Each layer only depends on the layers below
  it. Realism features are modules that sit on top of the core, never
  inside it.
- **One pipeline for 2D and 3D.** The renderer works in world space with
  cameras. 2D is orthographic projection plus batched quads; 3D adds
  meshes, lighting, and materials. There is no separate 2D engine.
- **RHI first.** Game code never touches a graphics API directly. The
  render hardware interface is the only boundary, so OpenGL, Vulkan, or
  Metal become swappable backends instead of rewrites.
- **Data-oriented where it matters.** Hot paths (transforms, batching,
  physics broadphase) use flat arrays and stable indices, not deep object
  graphs.

## Layer diagram

```
+--------------------------------------------------------+
|  Game / Sandbox                                        |
+--------------------------------------------------------+
|  Modules (opt-in): Physics, PBR, Shadows, GI, Audio,   |
|  UI, Scripting                                         |
+--------------------------------------------------------+
|  Engine Systems: Scene/ECS, Renderer, Assets, Input    |
+--------------------------------------------------------+
|  RHI (RenderDevice abstraction) + backends             |
+--------------------------------------------------------+
|  Platform: Window, Time, Filesystem, Threads           |
+--------------------------------------------------------+
|  Core: Math, Memory, Logging, Containers               |
+--------------------------------------------------------+
```

## Module map

| Path              | Layer    | Contents                                                          |
| ----------------- | -------- | ----------------------------------------------------------------- |
| `engine/core`     | Core     | Fixed-width types, logging, assertions                            |
| `engine/math`     | Core     | Vec2/3/4, Mat4, transforms; SIMD-friendly, header-heavy            |
| `engine/platform` | Platform | `Window` abstraction; headless implementation now, OS window later |
| `engine/rhi`      | RHI      | `RenderDevice` interface; null backend now, OpenGL 3.3 next        |
| `engine/renderer` | Systems  | Camera, draw lists, 2D batcher, forward 3D pass                   |
| `engine/scene`    | Systems  | Entities, transforms, component storage                           |
| `engine/assets`   | Systems  | Texture/mesh/shader loading, hot reload                           |
| `modules/*`       | Modules  | Physics, PBR/lighting, GI, audio, UI                              |
| `app/sandbox`     | App      | Engine smoke test: boots core, runs frames headless               |

## Rendering strategy

- **RHI surface (small, deliberate):** device creation, buffer/texture/
  shader/pipeline handles, command recording, frame begin/end. Designed to
  map onto OpenGL 3.3 today and Vulkan later without changing call sites.
- **2D path:** orthographic camera, one dynamic vertex buffer, texture
  atlas batching, sorted by material. Target: tens of thousands of sprites
  per frame.
- **3D path:** perspective camera, forward renderer with a directional
  light first, then point/spot lights, then shadow maps.
- **Realism ladder (each step is an opt-in module):**
  PBR materials -> cascade shadow maps -> SSAO -> screen-space reflections
  -> baked or real-time GI -> temporal AA / upscaling.

## Naming

Code lives in namespace `dreamsky`. Public headers use `.hpp` under
`engine/<module>/include/dreamsky/<module>/`; private implementation lives
in `engine/<module>/src/`.
