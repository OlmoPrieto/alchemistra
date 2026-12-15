#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

#include "render/Texture.h"

namespace render
{
  ImageData LoadImage(const std::string &sPath)
  {
    ImageData oImage;
    int iChannels = 0;
    stbi_uc *pPixels = stbi_load(sPath.c_str(), &oImage.width, &oImage.height, &iChannels, STBI_rgb_alpha);
    if (!pPixels)
    {
      oImage.width = oImage.height = 0;
      return oImage;
    }
    const size_t uSize = (size_t)oImage.width * (size_t)oImage.height * 4;
    oImage.rgba.assign(pPixels, pPixels + uSize);
    stbi_image_free(pPixels);
    return oImage;
  }
} // namespace render
