#include "render/RenderDevice.h"

namespace render
{
  namespace
  {
    // Null-rendering device for non-visual execution; draw and input operations intentionally do nothing.
    class CHeadlessDevice final : public IRenderDevice
    {
    public:
      bool Initialize(const WindowDesc &) override
      {
        m_ready = true;
        return true;
      }
      void Shutdown() override
      {
        m_ready = false;
      }
      bool BeginFrame(Color) override
      {
        return m_ready;
      }
      void EndFrame() override
      {
      }
      void DrawTriangle() override
      {
      }
      bool WindowShouldClose() const override
      {
        return !m_ready;
      }
      void PollEvents() override
      {
      }
      void DrawRect(Rect, Color, float, float) override
      {
      }
      void DrawLine(Vec2, Vec2, float, Color) override
      {
      }
      void DrawTexture(Texture, Rect, Rect, Color) override
      {
      }
      void DrawText(const char *, Vec2, float, Color) override
      {
      }
      Vec2 MeasureText(const char *pText, float fSize) const override
      {
        std::size_t uCount = 0;
        if (pText)
          while (*pText++)
            ++uCount;
        return {uCount * fSize * 0.6f, fSize};
      }
      Texture CreateTexture(const ImageData &oImage) override
      {
        return {++m_nextId, oImage.width, oImage.height};
      }
      void DestroyTexture(Texture) override
      {
      }
      void PushScissor(Rect) override
      {
      }
      void PopScissor() override
      {
      }
      void SetBlendMode(BlendMode) override
      {
      }
      void *NativeWindow() const override
      {
        return nullptr;
      }

    private:
      std::uint64_t m_nextId = 0;
      bool m_ready = false;
    };
  } // namespace

  std::unique_ptr<IRenderDevice> CreateHeadlessDevice()
  {
    return std::make_unique<CHeadlessDevice>();
  }
} // namespace render
