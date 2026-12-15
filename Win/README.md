# Windows Raylib game build

Open `alchemistra.slnx` in Visual Studio and build the `Debug|x64` configuration. This target builds the game with the original Raylib renderer.

Run `.\alchemistra.exe --play-raylib` to play. The current project does not build the Vulkan backend; `--play-vulkan` is not available until a separate Vulkan target is added.