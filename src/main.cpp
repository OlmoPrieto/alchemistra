#include "game/game_manager.h"
#include "render/RenderAPI.h"

#ifdef __ANDROID__
#include <android_native_app_glue.h>
#else
#include <cstring>
#include <filesystem>
#endif

namespace
{
#ifndef __ANDROID__
  void SetProjectWorkingDirectory()
  {
    std::filesystem::path oProjectRoot = std::filesystem::current_path();
    while (oProjectRoot.filename() == "Debug" || oProjectRoot.filename() == "Release" ||
           oProjectRoot.filename() == "build" || oProjectRoot.filename() == "win" || oProjectRoot.filename() == "mac" ||
           oProjectRoot.filename() == "bin" || oProjectRoot.filename() == "x64" || oProjectRoot.filename() == "x86")
      oProjectRoot = oProjectRoot.parent_path();
    std::filesystem::current_path(oProjectRoot);
  }
#endif

  int RunGame()
  {
#ifndef __ANDROID__
    SetProjectWorkingDirectory();
#endif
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

#ifdef __ANDROID__
extern "C" void android_main(struct android_app *pApp)
{
  render::SetAndroidApp(pApp);
  render::SelectBackend(render::Backend::Vulkan);
  RunGame();
  render::SetAndroidApp(nullptr);
}
#else
int main(int argc, char **argv)
{
  render::Backend eBackend = render::Backend::Raylib;
  if (argc > 1)
  {
    if (std::strcmp(argv[1], "--play-vulkan") == 0)
      eBackend = render::Backend::Vulkan;
    else if (std::strcmp(argv[1], "--play-metal") == 0)
      eBackend = render::Backend::Metal;
    else if (std::strcmp(argv[1], "--play-raylib") == 0)
      eBackend = render::Backend::Raylib;
  }
  render::SelectBackend(eBackend);
  return RunGame();
}
#endif
