# GFP-Dreamsky Roadmap

Each milestone must compile and run on its own. No milestone depends on an
unreleased one.

## M0 — Core bootstrap (current)

- [x] Repository, license, docs
- [x] CMake build with zero external dependencies
- [x] Core: fixed-width types, logging, assertions
- [x] Math: Vec2/3/4, Mat4 (identity, perspective, orthographic,
      translation, scaling, rotation, multiplication, inverse)
- [x] Platform: `Window` abstraction + headless implementation
- [x] RHI: `RenderDevice` interface + null backend
- [x] Sandbox app that boots the engine, runs simulated frames, and
      self-checks math

## M1 — First pixels (current)

- [x] OpenGL 3.3 RHI backend: hand-rolled core function loader (zero
      dependencies), graceful failure when no context is available
- [x] Device viewport + clear path, frame statistics
- [ ] GLFW window backend (needs a desktop machine to compile-verify;
      the CI sandbox has no X11/GLFW dev packages)
- [ ] Clear-to-color frames in a real window
- [ ] Frame timing (delta time, FPS counter)

## M2 — 2D that ships

- [ ] Orthographic camera, sprite batcher (dynamic VB, atlas batching)
- [ ] Texture loading (stb_image, vendored)
- [ ] Shader pipeline via RHI
- [ ] Text rendering (bitmap font first, SDF later)

## M3 — 3D foundations

- [ ] Perspective camera, mesh loading (glTF subset)
- [ ] Forward renderer: directional light, Blinn-Phong first
- [ ] Scene graph / transform hierarchy
- [ ] Input abstraction (keyboard, mouse, gamepad)

## M4 — Simulation

- [ ] ECS-lite: stable entity IDs, component arrays
- [ ] Physics module: AABB/sphere broadphase, rigid bodies, raycasts
- [ ] Asset hot reload

## M5 — Realism ladder (opt-in modules, each independently shippable)

- [ ] PBR materials (metallic/roughness, IBL)
- [ ] Cascaded shadow maps
- [ ] SSAO
- [ ] Screen-space reflections
- [ ] GI: baked lightmaps first, then real-time (probe or Voxel/RT path)
- [ ] Post-processing stack: bloom, tonemapping, TAA, upscaling

## Non-goals

- Built-in editor in the core (separate tool, talks to the runtime)
- Networking in the core (module if ever)
- Supporting pre-OpenGL 3.3 / pre-Vulkan 1.1 hardware
