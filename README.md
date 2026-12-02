# GFP-Dreamsky

A small, modular game engine with a unified 2D/3D pipeline, built to scale
from sprites to physically-based realism without changing engines.

## Design goals

1. **Small core.** The engine core is a thin, dependency-light layer:
   math, memory, logging, platform abstraction, and a render hardware
   interface (RHI). Everything else is an optional module.
2. **Unified 2D and 3D.** 2D is not a separate pipeline; it is a special
   case of 3D (orthographic camera, sprites as textured quads, a batching
   fast path). One scene graph, one renderer.
3. **Optional realism.** PBR, soft shadows, global illumination, and
   advanced physics live in opt-in modules that are compiled in only when
   a project uses them, so shipping a 2D game does not pay for GI.

## Status

Milestone 0 (core bootstrap) is in progress. See
[docs/ROADMAP.md](docs/ROADMAP.md) for the full plan and
[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the technical design.

## Building

Requires CMake 3.16+ and a C++20 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/app/dreamsky-sandbox
```

The current build has zero external dependencies and runs headless.

## License

Apache License 2.0. See [LICENSE](LICENSE).
