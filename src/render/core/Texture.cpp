#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#ifdef LoadImage
#undef LoadImage
#endif
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

#include "render/Texture.h"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>

namespace render
{
  namespace
  {
    bool ReadFileStream(const std::filesystem::path &oFilePath, std::vector<std::uint8_t> &vctOutBytes)
    {
      std::ifstream oFile(oFilePath, std::ios::binary | std::ios::ate);
      if (!oFile)
        return false;
      const auto iSize = oFile.tellg();
      if (iSize <= 0)
        return false;
      vctOutBytes.resize((std::size_t)iSize);
      oFile.seekg(0);
      oFile.read(reinterpret_cast<char *>(vctOutBytes.data()), (std::streamsize)vctOutBytes.size());
      if (!oFile)
      {
        vctOutBytes.clear();
        return false;
      }
      return true;
    }
  } // namespace

  bool ReadAssetBytes(const std::string &sPath, std::vector<std::uint8_t> &vctOutBytes)
  {
    vctOutBytes.clear();
    if (sPath.empty())
      return false;

#if defined(__ANDROID__)
    // TODO(android): Load APK assets via AAssetManager_open(pAssetManager, sRelativePath, AASSET_MODE_BUFFER)
    // after stripping an optional leading "assets/" prefix.
    return ReadFileStream(sPath, vctOutBytes);
#else
    if (ReadFileStream(sPath, vctOutBytes))
      return true;

#if defined(_WIN32)
    wchar_t awExecutable[MAX_PATH]{};
    const DWORD uLength = GetModuleFileNameW(nullptr, awExecutable, MAX_PATH);
    if (uLength > 0)
      return ReadFileStream(std::filesystem::path(awExecutable).parent_path() / sPath, vctOutBytes);
#elif defined(__APPLE__)
    std::uint32_t uSize = 0;
    _NSGetExecutablePath(nullptr, &uSize);
    if (uSize > 0)
    {
      std::string sExecutable(uSize, '\0');
      if (_NSGetExecutablePath(sExecutable.data(), &uSize) == 0)
      {
        const std::filesystem::path oExeDir = std::filesystem::path(sExecutable.c_str()).parent_path();
        if (ReadFileStream(oExeDir / sPath, vctOutBytes))
          return true;
        if (ReadFileStream(oExeDir.parent_path() / "Resources" / sPath, vctOutBytes))
          return true;
      }
    }
#endif
    return false;
#endif
  }

  ImageData LoadImage(const std::string &sPath)
  {
    ImageData oImage;
    std::vector<std::uint8_t> vctBytes;
    if (!ReadAssetBytes(sPath, vctBytes) || vctBytes.size() > (std::size_t)std::numeric_limits<int>::max())
      return oImage;

    int iChannels = 0;
    stbi_uc *pPixels =
        stbi_load_from_memory(vctBytes.data(), (int)vctBytes.size(), &oImage.width, &oImage.height, &iChannels,
                              STBI_rgb_alpha);
    if (!pPixels)
    {
      oImage.width = 0;
      oImage.height = 0;
      return oImage;
    }
    const std::size_t uSize = (std::size_t)oImage.width * (std::size_t)oImage.height * 4u;
    oImage.rgba.assign(pPixels, pPixels + uSize);
    stbi_image_free(pPixels);
    return oImage;
  }
} // namespace render
