#include "raylib/raylib.h"

#undef LIGHTGRAY
#undef GRAY
#undef DARKGRAY
#undef YELLOW
#undef GOLD
#undef RED
#undef GREEN
#undef BLUE
#undef PURPLE
#undef SKYBLUE
#undef WHITE
#undef BLACK
#undef BLANK

#include "render/RenderDevice.h"

#include <unordered_map>
#include <unordered_set>

namespace render
{
  namespace
  {
    ::Color ToRaylib(Color c) { return {c.r, c.g, c.b, c.a}; }
    ::Rectangle ToRaylib(Rect r) { return {r.x, r.y, r.width, r.height}; }
    ::Vector2 ToRaylib(Vec2 v) { return {v.x, v.y}; }

    class CRaylibDevice final : public IRenderDevice
    {
    public:
      bool Initialize(const WindowDesc &d) override
      {
        ::InitWindow(d.width, d.height, d.title);
        if (d.vsync)
          ::SetWindowState(FLAG_VSYNC_HINT);
        return ::IsWindowReady();
      }
      void Shutdown() override
      {
        for (auto &p : m_textures)
          if (m_renderTargetTextureIds.find(p.first) == m_renderTargetTextureIds.end())
            ::UnloadTexture(p.second);
        m_textures.clear();
        for (auto &p : m_targets) ::UnloadRenderTexture(p.second);
        m_targets.clear();
        m_renderTargetTextureIds.clear();
        if (::IsWindowReady()) ::CloseWindow();
      }
      bool BeginFrame(Color c) override
      {
        if (!::IsWindowReady() || ::WindowShouldClose()) return false;
        ::BeginDrawing();
        ::ClearBackground(ToRaylib(c));
        return true;
      }
      void EndFrame() override
      {
        ::EndDrawing();
        m_polledInEndFrame = true;
      }
      void DrawTriangle() override { ::DrawTriangle({0, 0}, {100, 0}, {50, 100}, ToRaylib(render::WHITE)); }
      bool WindowShouldClose() const override { return !::IsWindowReady() || ::WindowShouldClose(); }
      void PollEvents() override
      {
        if (m_polledInEndFrame)
        {
          m_polledInEndFrame = false;
          return;
        }
        ::PollInputEvents();
      }
      void CloseWindow() override { ::CloseWindow(); }
      void SetTargetFPS(unsigned int fps) override { ::SetTargetFPS((int)fps); }
      float GetFrameTime() const override { return ::GetFrameTime(); }
      double GetTime() const override { return ::GetTime(); }
      int GetScreenWidth() const override { return ::GetScreenWidth(); }
      int GetScreenHeight() const override { return ::GetScreenHeight(); }
      Vec2 GetMousePosition() const override
      {
        ::Vector2 p = ::GetMousePosition(); return {p.x, p.y};
      }
      bool IsKeyPressed(Key k) const override { return ::IsKeyPressed(ToKey(k)); }
      bool IsKeyDown(Key k) const override { return ::IsKeyDown(ToKey(k)); }
      bool IsMouseButtonPressed(MouseButton b) const override { return ::IsMouseButtonPressed(ToMouse(b)); }
      bool IsMouseButtonDown(MouseButton b) const override { return ::IsMouseButtonDown(ToMouse(b)); }
      bool IsMouseButtonReleased(MouseButton b) const override { return ::IsMouseButtonReleased(ToMouse(b)); }
      int GetCharPressed() override { return ::GetCharPressed(); }
      const char *GetClipboardText() const override { return ::GetClipboardText(); }
      void SetClipboardText(const char *s) override { ::SetClipboardText(s ? s : ""); }
      void DrawRect(Rect r, Color c, float radius, float border) override
      {
        const float minDim = r.width < r.height ? r.width : r.height;
        float roundness = (radius > 0.0f && minDim > 0.0f) ? (radius / (minDim * 0.5f)) : 0.0f;
        if (roundness > 1.0f)
          roundness = 1.0f;
        if (border > 0.0f)
        {
          if (roundness > 0.0f)
            ::DrawRectangleRoundedLinesEx(ToRaylib(r), roundness, 8, border, ToRaylib(c));
          else
            ::DrawRectangleLinesEx(ToRaylib(r), border, ToRaylib(c));
          return;
        }
        if (roundness > 0.0f)
          ::DrawRectangleRounded(ToRaylib(r), roundness, 8, ToRaylib(c));
        else
          ::DrawRectangleRec(ToRaylib(r), ToRaylib(c));
      }
      void DrawLine(Vec2 a, Vec2 b, float t, Color c) override
      {
        ::DrawLineEx(ToRaylib(a), ToRaylib(b), t, ToRaylib(c));
      }
      void DrawTexture(Texture t, Rect s, Rect d, Color c) override { DrawTexturePro(t, s, d, {}, 0, c); }
      void DrawTexturePro(Texture t, Rect s, Rect d, Vec2 o, float rot, Color c) override
      {
        auto it = m_textures.find(t.id); if (it == m_textures.end()) return;
        ::DrawTexturePro(it->second, ToRaylib(s), ToRaylib(d), ToRaylib(o), rot, ToRaylib(c));
      }
      void DrawText(const char *s, Vec2 p, float z, Color c) override
      {
        ::DrawText(s ? s : "", (int)p.x, (int)p.y, (int)z, ToRaylib(c));
      }
      void DrawText(const char *s, Vec2 p, float z, float spacing, Color c) override
      {
        ::DrawTextEx(::GetFontDefault(), s ? s : "", ToRaylib(p), z, spacing, ToRaylib(c));
      }
      Vec2 MeasureText(const char *s, float z) const override
      {
        return MeasureText(s, z, z / 10.0f);
      }
      Vec2 MeasureText(const char *s, float z, float spacing) const override
      {
        ::Vector2 v = ::MeasureTextEx(::GetFontDefault(), s ? s : "", z, spacing);
        return {v.x, v.y};
      }
      Texture CreateTexture(const ImageData &img) override
      {
        if (img.width <= 0 || img.height <= 0 || img.rgba.empty()) return {};
        ::Image data{const_cast<std::uint8_t *>(img.rgba.data()), img.width, img.height, 1,
                     PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        ::Texture2D texture = ::LoadTextureFromImage(data);
        if (!texture.id) return {};
        const uint64_t id = ++m_nextId; m_textures.emplace(id, texture);
        return {id, texture.width, texture.height};
      }
      RenderTexture CreateRenderTexture(int w, int h) override
      {
        ::RenderTexture2D target = ::LoadRenderTexture(w, h);
        if (!target.id) return {};
        const uint64_t targetId = ++m_nextId, textureId = ++m_nextId;
        m_targets.emplace(targetId, target); m_textures.emplace(textureId, target.texture);
        m_renderTargetTextureIds.insert(textureId);
        return {targetId, {textureId, target.texture.width, target.texture.height}};
      }
      void DestroyRenderTexture(RenderTexture t) override
      {
        auto it = m_targets.find(t.id); if (it == m_targets.end()) return;
        ::UnloadRenderTexture(it->second); m_targets.erase(it); m_textures.erase(t.texture.id);
        m_renderTargetTextureIds.erase(t.texture.id);
      }
      void BeginRenderTexture(RenderTexture t) override
      {
        auto it = m_targets.find(t.id); if (it != m_targets.end()) ::BeginTextureMode(it->second);
      }
      void EndRenderTexture() override { ::EndTextureMode(); }
      void Clear(Color c) override { ::ClearBackground(ToRaylib(c)); }
      void DestroyTexture(Texture t) override
      {
        auto it = m_textures.find(t.id); if (it != m_textures.end()) { ::UnloadTexture(it->second); m_textures.erase(it); }
      }
      void SetTextureFilter(Texture t, Filter f) override
      {
        auto it = m_textures.find(t.id); if (it != m_textures.end()) ::SetTextureFilter(it->second, f == Filter::Nearest ? ::TEXTURE_FILTER_POINT : ::TEXTURE_FILTER_BILINEAR);
      }
      void PushScissor(Rect r) override { ::BeginScissorMode((int)r.x, (int)r.y, (int)r.width, (int)r.height); }
      void PopScissor() override { ::EndScissorMode(); }
      void SetBlendMode(BlendMode b) override
      {
        if (m_blendMode != BlendMode::Alpha)
          ::EndBlendMode();
        if (b != BlendMode::Opaque)
          ::BeginBlendMode(b == BlendMode::Additive ? BLEND_ADDITIVE : BLEND_ALPHA);
        m_blendMode = b;
      }
      void *NativeWindow() const override { return ::GetWindowHandle(); }

    private:
      static int ToKey(Key k)
      {
        switch (k) { case Key::Escape: return ::KEY_ESCAPE; case Key::Left: return ::KEY_LEFT; case Key::Right: return ::KEY_RIGHT;
          case Key::Backspace: return ::KEY_BACKSPACE; case Key::Delete: return ::KEY_DELETE; case Key::LeftControl: return ::KEY_LEFT_CONTROL;
          case Key::RightControl: return ::KEY_RIGHT_CONTROL; case Key::V: return ::KEY_V; case Key::R: return ::KEY_R; case Key::P: return ::KEY_P;
          default: return ::KEY_NULL; }
      }
      static int ToMouse(MouseButton b)
      {
        switch (b) { case MouseButton::Left: return ::MOUSE_BUTTON_LEFT; case MouseButton::Right: return ::MOUSE_BUTTON_RIGHT;
          case MouseButton::Middle: return ::MOUSE_BUTTON_MIDDLE; default: return ::MOUSE_BUTTON_LEFT; }
      }
      uint64_t m_nextId = 0;
      std::unordered_map<uint64_t, ::Texture2D> m_textures;
      std::unordered_map<uint64_t, ::RenderTexture2D> m_targets;
      std::unordered_set<uint64_t> m_renderTargetTextureIds;
      BlendMode m_blendMode = BlendMode::Alpha;
      bool m_polledInEndFrame = false;
    };
  }

  std::unique_ptr<IRenderDevice> CreateRaylibDevice() { return std::make_unique<CRaylibDevice>(); }
}
