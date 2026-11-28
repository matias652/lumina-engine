# Getting Started with Lumina Engine

## Requirements

- A C++17 compiler
- CMake 3.14 or newer
- SDL3 (CMake can fetch the pinned preview when unavailable)
- Lua 5.4 and sol2 for scripting (fetched automatically unless system Lua is found)
- Box2D 2.4.1 is optional and fetched when unavailable

## Build from source

```bash
git clone https://github.com/matias652/lumina-engine.git
cd lumina-engine
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Run the sandbox:

```bash
./build/bin/LuminaEngineExample
```

Run a Lua project:

```bash
./build/bin/LuminaEngineExample /absolute/or/relative/path/to/main.lua
```

## Install and consume

```bash
cmake --install build --prefix "$HOME/.local"
```

Then configure a consumer project with:

```cmake
find_package(LuminaEngine CONFIG REQUIRED)
target_link_libraries(MyGame PRIVATE LuminaEngine::LuminaEngine)
```

The package exports the engine target and headers. Its runtime development dependencies (SDL3, and Lua/Box2D when enabled) must also be available to the consumer toolchain.

## Minimal application

```cpp
#include <LuminaEngine/LuminaEngine.h>

int main() {
    Lumina::Engine engine;
    if (!engine.Initialize("My Game", 1280, 720)) return 1;
    engine.Run();
    engine.Shutdown();
    return 0;
}
```
