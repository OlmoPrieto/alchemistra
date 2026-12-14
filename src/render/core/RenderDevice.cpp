#include "render/RenderDevice.h"

#include <stdexcept>

namespace render
{
  namespace
  {
    std::unique_ptr<IRenderDevice> s_device;
  }

  IRenderDevice& Device()
  {
    if (!s_device)
      throw std::runtime_error("Render API was used before Initialize()");
    return *s_device;
  }

  void SetDevice(std::unique_ptr<IRenderDevice> device)
  {
    s_device = std::move(device);
  }
}
