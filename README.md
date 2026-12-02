# Minecraft Animation Studio

A clean C++-first desktop application for creating Minecraft-style 3D animations. Python is an optional scripting/automation layer; it is not required to launch the application.

## Current milestone: Foundation

This first milestone establishes:
- A native desktop window and real-time viewport surface
- A modular workspace model (Modeling, Animation, Rendering)
- A dockable Dear ImGui interface
- A small CMake-based build with dependencies isolated behind FetchContent

No legacy Rust code is part of this implementation.

## Requirements

- CMake 3.24+
- A C++20 compiler
- Git
- OpenGL development files / driver
- Python 3.10+ only if `MCA_ENABLE_PYTHON=ON`

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run `build/MinecraftAnimationStudio` (on Windows: `build/Release/MinecraftAnimationStudio.exe`).

## Optional Python scripting

```sh
cmake -S . -B build -DMCA_ENABLE_PYTHON=ON
cmake --build build --config Release
```

## Architecture

- `app/`: application lifecycle and UI composition
- `core/`: workspace contracts and workspace switching
- `engine/`: future renderer, scene, asset, and animation systems
- `python/`: optional Python bridge
- `resources/`: application assets

## Roadmap

1. Foundation and workspace shell (current)
2. 3D viewport, camera controls, grid, and transform gizmos
3. Minecraft block/character primitives and scene graph
4. Rigging, keyframe timeline, and animation playback
5. Materials, textures, lighting, and rendering/export
6. Import/export pipeline and Python automation

The project will keep each subsystem behind a small interface so features can be developed and tested independently.
