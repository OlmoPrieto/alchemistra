#include <iostream>
#include <cassert>
#ifndef __ANDROID__
#include <filesystem>
#include <algorithm>
#include <cctype>
#endif

#include "game/game_manager.h"

int main(int argc, char** argv)
{
#ifndef __ANDROID__
  // Fix working directory
  std::filesystem::path oCurrentPath = std::filesystem::current_path();
  bool bAnotherFolder = true;
  while (bAnotherFolder)
  {
    std::string sCurrentFolderName = oCurrentPath.filename().string();
    std::transform(sCurrentFolderName.begin(), sCurrentFolderName.end(), sCurrentFolderName.begin(), ::tolower);
    if (sCurrentFolderName == "debug" || sCurrentFolderName == "release" ||
        sCurrentFolderName == "build" || sCurrentFolderName == "win" ||
        sCurrentFolderName == "bin"   || sCurrentFolderName == "x64" ||
        sCurrentFolderName == "x86")
    {
      oCurrentPath = oCurrentPath.parent_path();
    }
    else
    {
      bAnotherFolder = false;
    }
  }
  std::filesystem::current_path(oCurrentPath);

  CGameManager& oGameManager = CGameManager::GetInstance();
  oGameManager.Init();

  while (oGameManager.WantClose() == false)
  {
    oGameManager.Loop();
  }

  oGameManager.Destroy();
#else
  (void)argc;
  (void)argv;

  CGameManager& oGameManager = CGameManager::GetInstance();
  oGameManager.Init();

  while (oGameManager.WantClose() == false)
  {
    oGameManager.Loop();
  }

  oGameManager.Destroy();
#endif

  return 0;
}
