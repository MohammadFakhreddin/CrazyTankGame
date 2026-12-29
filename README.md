# Crazy Tank Game

A tank game built on the [MFA engine](https://github.com/MohammadFakhreddin/MFA_EngineTemplate), which is included as a git submodule at `engine/`.

## Requirements

- CMake 3.21 or newer.
- A C++23 compiler with `std::format`: GCC 13 or newer (tested with GCC 14), or a recent MSVC or Clang.
- The Vulkan SDK, or at least `glslc`: the engine compiles its shaders at build time.
- OpenMP.

## How to build

Clone the repository. The first configure fetches the engine submodule and the engine's own submodules that the game needs; `--recurse-submodules` also works, but it downloads libraries the game doesn't use, such as SDL2_mixer.

```bash
git clone https://github.com/MohammadFakhreddin/CrazyTankGame.git
cd CrazyTankGame
```

For a debug build:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/executables/crazy-tank-game/CrazyTankGame
```

Use `-DCMAKE_BUILD_TYPE=Release` for a release build. On Ubuntu 22.04, add `-DCMAKE_CXX_COMPILER=g++-14 -DCMAKE_C_COMPILER=gcc-14`; GCC 14 comes from the `ppa:ubuntu-toolchain-r/test` PPA. With Visual Studio, run `cmake -S . -B build` and open the generated solution.

## Layout

- `engine/`: the MFA engine submodule. The game links `mfa::render`.
- `executables/crazy-tank-game/`: the game. Its own 2D physics, in `physics_2d/`, lives here; it is not the engine's `mfa::physics2d`.
- `executables/mesh-viewer/`: a model viewer used during development.
- `executables/common/`: render utilities from the 2024 engine that only this project uses: the flat-shading, line, point and text pipelines, and the mesh, line, point and font renderers. They stay here until they move into the engine.
- `assets/`: models, and the shaders of the pipelines in `executables/common/`. The flat-shading and text shaders are recompiled from their `.hlsl` sources at startup; `npm run compile-shaders` compiles the line, point and flat-shading shaders by hand.
