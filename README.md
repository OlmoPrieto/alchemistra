# alchemistra

A simple C++ project using GCC and VS Code.

## Requirements

- GCC/G++ compiler (installed via MSYS2)
- VS Code with C/C++ extension

## Building

The new renderer build is defined in the root `CMakeLists.txt`. Its
`ALCHEMISTRA_HEADLESS` mode is for compile/link validation only. The Vulkan
backend is not implemented yet; Vulkan and GLFW package discovery currently
only prepares the dependency path for that backend.

```powershell
cmake -S . -B build/cmake -DALCHEMISTRA_HEADLESS=ON
cmake --build build/cmake
```

Using VS Code task (Ctrl+Shift+B):
- Compiles with g++ to generate alchemistra.exe

Or from command line:
```bash
g++ src/main.cpp -o alchemistra.exe -std=c++17 -I include
```

## Running

From VS Code:
- Press Ctrl+Shift+D to run the "Run C++ Program" task

Or from command line:
```bash
.\alchemistra.exe
```

## Project Structure

- `src/` - Source files
- `include/` - Header files
- `.vscode/` - VS Code configuration
  - `tasks.json` - Build and run tasks
  - `c_cpp_properties.json` - IntelliSense configuration
  - `settings.json` - Editor settings (2-space indentation)
