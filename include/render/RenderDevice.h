#pragma once

#include "render/Types.h"
#include "render/Texture.h"
#include "render/Shader.h"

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
    virtual void DrawTriangle() = 0;
    virtual bool WindowShouldClose() const = 0;
    virtual void PollEvents() = 0;
    virtual void CloseWindow() {}
    virtual void SetTargetFPS(unsigned int) {}
    virtual float GetFrameTime() const { return 0.0f; }
    virtual double GetTime() const { return 0.0; }
    virtual int GetScreenWidth() const { return 0; }
    virtual int GetScreenHeight() const { return 0; }
    virtual Vec2 GetMousePosition() const { return {}; }
    virtual bool IsKeyPressed(Key) const { return false; }
    virtual bool IsKeyDown(Key) const { return false; }
    virtual bool IsMouseButtonPressed(MouseButton) const { return false; }
    virtual bool IsMouseButtonDown(MouseButton) const { return false; }
    virtual bool IsMouseButtonReleased(MouseButton) const { return false; }
    virtual int GetCharPressed() { return 0; }
    virtual const char* GetClipboardText() const { return ""; }
    virtual void SetClipboardText(const char*) {}
    virtual void DrawRect(Rect rect, Color color, float radius = 0.0f, float border = 0.0f) = 0;
    virtual void DrawLine(Vec2 from, Vec2 to, float thickness, Color color) = 0;
    virtual void DrawTexture(Texture texture, Rect source, Rect destination, Color tint) = 0;
    virtual void DrawTexturePro(Texture texture, Rect source, Rect destination, Vec2, float, Color tint)
    { DrawTexture(texture, source, destination, tint); }
    virtual void DrawText(const char* text, Vec2 position, float size, Color color) = 0;
    virtual void DrawText(const char* text, Vec2 position, float size, float, Color color)
    { DrawText(text, position, size, color); }
    virtual Vec2 MeasureText(const char* text, float size) const = 0;
    virtual Texture CreateTexture(const ImageData& image) = 0;
    virtual RenderTexture CreateRenderTexture(int, int) { return {}; }
    virtual void DestroyRenderTexture(RenderTexture) {}
    virtual void BeginRenderTexture(RenderTexture) {}
    virtual void EndRenderTexture() {}
    virtual void Clear(Color) {}
    virtual void DestroyTexture(Texture texture) = 0;
    virtual void SetTextureFilter(Texture, Filter) {}
    virtual void PushScissor(Rect rect) = 0;
    virtual void PopScissor() = 0;
    virtual void SetBlendMode(BlendMode mode) = 0;
    virtual Shader LoadShader(const std::string&, const std::string&) { return {}; }
    virtual void UseShader(Shader) {}
    virtual void SetUniform(Shader, const char*, float) {}
    virtual void SetUniform(Shader, const char*, const float*, std::uint32_t) {}
    virtual void DestroyShader(Shader) {}
    virtual void* NativeWindow() const = 0;
  };

  std::unique_ptr<IRenderDevice> CreateVulkanDevice();
  std::unique_ptr<IRenderDevice> CreateMetalDevice();
  std::unique_ptr<IRenderDevice> CreateHeadlessDevice();
  IRenderDevice& Device();
  void SetDevice(std::unique_ptr<IRenderDevice> device);
}
