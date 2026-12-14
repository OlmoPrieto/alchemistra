# Windows Vulkan renderer and Raylib-call compatibility build

Open `alchemistra.slnx` in Visual Studio 2026 and build the `Debug|x64` configuration. The default executable remains the standalone Vulkan triangle test. The complete game and UI sources are also compiled against `render/RaylibCompat.h` so the existing Raylib-style call sites are checked without editing them.

Requirements:

- Visual Studio C++ desktop workload
- Vulkan SDK, including `glslc`
- `VULKAN_SDK` set by the SDK installer (the project has a fallback for `C:\VulkanSDK\1.4.363.1`)

MSBuild compiles `assets/shaders/triangle.vert` and `triangle.frag` to SPIR-V under `build/win/<Configuration>/shaders/`. Run the executable with that output directory as its working directory; Visual Studio is configured to do this.

Smoke runs from `build/win/Debug`:

```powershell
.\alchemistra.exe --render-smoke
.\alchemistra.exe --game-render-smoke
```

The first exercises textures, generated images, render textures, sprites, shapes, text, clipping, filtering, and a custom shader. The second initializes `CGameManager` and renders one frame using the current game source. Both exit when the smoke frame finishes.

For an interactive session, run `.\alchemistra.exe --renderer-demo` to keep the standalone Vulkan 2D demo open, or `.\alchemistra.exe --play` to run the game loop using the existing Raylib-style game calls through the compatibility renderer. In `--play`, Escape or closing the window exits the game.

To switch the game source later without changing its drawing calls, replace `#include "raylib/raylib.h"` in `include/game/game_manager.h` with `#include "render/RaylibCompat.h"`, remove the Raylib library from the game target, and enable the game loop in `src/main.cpp`. The main loop should call `render::PollEvents()` before each `CGameManager::Loop()` and also exit when `render::WindowShouldClose()` is true. The Windows project currently uses a forced include of the compatibility header only to compile and validate the unchanged game sources.

The Vulkan backend now supports the game’s current 2D calls: window/input/time, image and PNG loading, texture upload/filtering, an offscreen render target, textured/tinted/rotated quads, colored and rounded rectangles, lines, bitmap text, scissors, blending, and a vertex batcher. `stb_image` is the only image decoder. The built-in font is a compact 5×7 ASCII font; non-ASCII input displays as `?`.

Custom GLSL shaders use the same vertex inputs as `sprite.vert`, descriptor set 0 binding 0 for `sampler2D`, and a 128-byte push-constant block. `SetUniform` writes to `user0` through `user6` (or `userData[0]` through `userData[6]`), each a `vec4`. See `assets/shaders/README.md` for the shader contract and compile command.

The vendored GLFW dependency is GLFW 3.1.1 with a small `GLFW_NO_API` backport; replace it with a maintained release when network access is available.
