#include "render/RenderDevice.h"

namespace render
{
  namespace
  {
    class CHeadlessDevice final : public IRenderDevice
    {
    public:
      bool Initialize(const WindowDesc&) override { m_ready = true; return true; }
      void Shutdown() override { m_ready = false; }
      bool BeginFrame(Color) override { return m_ready; }
      void EndFrame() override {}
      void DrawTriangle() override {}
      bool WindowShouldClose() const override { return !m_ready; }
      void PollEvents() override {}
      void DrawRect(Rect, Color, float, float) override {}
      void DrawLine(Vec2, Vec2, float, Color) override {}
      void DrawTexture(Texture, Rect, Rect, Color) override {}
      void DrawText(const char*, Vec2, float, Color) override {}
      Vec2 MeasureText(const char* text, float size) const override
      {
        std::size_t count = 0;
        if (text) while (*text++) ++count;
        return { count * size * 0.6f, size };
      }
      Texture CreateTexture(const ImageData& image) override
      {
        return { ++m_nextId, image.width, image.height };
      }
      void DestroyTexture(Texture) override {}
      void PushScissor(Rect) override {}
      void PopScissor() override {}
      void SetBlendMode(BlendMode) override {}
      void* NativeWindow() const override { return nullptr; }
    private:
      std::uint64_t m_nextId = 0;
      bool m_ready = false;
    };
  }

  std::unique_ptr<IRenderDevice> CreateHeadlessDevice()
  {
    return std::make_unique<CHeadlessDevice>();
  }
}
