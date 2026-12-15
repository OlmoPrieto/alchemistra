#include "game/game_manager.h"
#include "render/RenderAPI.h"

#include <cstring>
#include <filesystem>

namespace
{
  void SetProjectWorkingDirectory()
  {
    std::filesystem::path oProjectRoot = std::filesystem::current_path();
    while (oProjectRoot.filename() == "Debug" || oProjectRoot.filename() == "Release" ||
           oProjectRoot.filename() == "build" || oProjectRoot.filename() == "win" || oProjectRoot.filename() == "bin" ||
           oProjectRoot.filename() == "x64" || oProjectRoot.filename() == "x86")
      oProjectRoot = oProjectRoot.parent_path();
    std::filesystem::current_path(oProjectRoot);
  }

  int RunGame()
  {
    SetProjectWorkingDirectory();
    CGameManager &oGameManager = CGameManager::GetInstance();
    oGameManager.Init();
    if (!IsWindowReady())
      return 1;
    while (!oGameManager.WantClose() && !WindowShouldClose())
    {
      render::PollEvents();
      oGameManager.Loop();
    }
    oGameManager.Destroy();
    render::Shutdown();
    return 0;
  }
}

int main(int argc, char **argv)
{
  const bool bVulkan = argc > 1 && std::strcmp(argv[1], "--play-vulkan") == 0;
  render::SelectBackend(bVulkan ? render::Backend::Vulkan : render::Backend::Raylib);
  return RunGame();
}
