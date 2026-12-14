#pragma once

#include "render/Types.h"

#include <memory>
#include <string>
#include <vector>

namespace render
{
  struct ImageData
  {
    int width = 0;
    int height = 0;
    std::vector<std::uint8_t> rgba;
  };

  using Image = ImageData;
  using Texture2D = Texture;
  using RenderTexture2D = RenderTexture;

  ImageData LoadImage(const std::string& path);
  Texture CreateTexture(const ImageData& image);
  Texture LoadTexture(const std::string& path);
  void DestroyTexture(Texture& texture);
  void SetTextureFilter(Texture texture, Filter filter);
}
