#pragma once

#include "render/Types.h"
#include "render/Texture.h"

#include <memory>

namespace render
{
  class IRenderDevice
  {
  public:
    virtual ~IRenderDevice() = default;
    virtual bool Initialize(const WindowDesc& desc) = 0;
    virtual void Shutdown() = 0;
    virtual bool BeginFrame(Color clear) = 0;
    virtual void EndFrame() = 0;
    virtual void DrawRect(Rect rect, Color color, float radius = 0.0f, float border = 0.0f) = 0;
    virtual void DrawLine(Vec2 from, Vec2 to, float thickness, Color color) = 0;
    virtual void DrawTexture(Texture texture, Rect source, Rect destination, Color tint) = 0;
    virtual void DrawText(const char* text, Vec2 position, float size, Color color) = 0;
    virtual Vec2 MeasureText(const char* text, float size) const = 0;
    virtual Texture CreateTexture(const ImageData& image) = 0;
    virtual void DestroyTexture(Texture texture) = 0;
    virtual void PushScissor(Rect rect) = 0;
    virtual void PopScissor() = 0;
    virtual void SetBlendMode(BlendMode mode) = 0;
    virtual void* NativeWindow() const = 0;
  };

  std::unique_ptr<IRenderDevice> CreateVulkanDevice();
  std::unique_ptr<IRenderDevice> CreateMetalDevice();
  std::unique_ptr<IRenderDevice> CreateHeadlessDevice();
  IRenderDevice& Device();
  void SetDevice(std::unique_ptr<IRenderDevice> device);
}
