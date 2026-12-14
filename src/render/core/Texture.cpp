#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

#include "render/Texture.h"

namespace render
{
  ImageData LoadImage(const std::string& path)
  {
    ImageData image;
    int channels = 0;
    stbi_uc* pixels = stbi_load(path.c_str(), &image.width, &image.height, &channels, STBI_rgb_alpha);
    if (!pixels)
    {
      image.width = image.height = 0;
      return image;
    }
    const size_t size = (size_t)image.width * (size_t)image.height * 4;
    image.rgba.assign(pixels, pixels + size);
    stbi_image_free(pixels);
    return image;
  }
}
