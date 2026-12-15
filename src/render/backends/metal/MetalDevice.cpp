#include "render/RenderDevice.h"

namespace render
{
  // Metal is a reserved backend entry point; implementation is pending, so selection fails initialization.
  std::unique_ptr<IRenderDevice> CreateMetalDevice()
  {
    return nullptr;
  }
} // namespace render
