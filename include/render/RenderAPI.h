#pragma once

#include "render/RenderDevice.h"
#include "render/Shader.h"
#include "render/Texture.h"
#include "render/Window.h"

#include <string>
#include <cstring>

namespace render
{
  bool Initialize(const WindowDesc& desc, Backend backend = Backend::Vulkan);
  inline void InitWindow(int width, int height, const char* title)
  { Initialize({ width, height, title, true, false }, Backend::Vulkan); }
  void Shutdown();
  inline void CloseWindow() { Shutdown(); }
  Texture LoadTexture(const std::string& path);
  Texture CreateTexture(const ImageData& image);
  ImageData GenImageColor(int width, int height, Color color);
  Texture LoadTextureFromImage(const ImageData& image);
  void DestroyTexture(Texture& texture);
  void UnloadTexture(Texture& texture);
  inline void UnloadImage(ImageData& image) { image = {}; }
  RenderTexture LoadRenderTexture(int width, int height);
  void UnloadRenderTexture(RenderTexture& target);
  void BeginTextureMode(RenderTexture target);
  void EndTextureMode();
  void ClearBackground(Color color);
  void SetTextureFilter(Texture texture, Filter filter);
  void SetBlendMode(BlendMode mode);
  Shader LoadShader(const std::string& vertexSpirv, const std::string& fragmentSpirv);
  void UseShader(Shader shader);
  void SetUniform(Shader shader, const char* name, float value);
  void SetUniform(Shader shader, const char* name, const float* values, std::uint32_t count);
  void DestroyShader(Shader& shader);
  void SetClipboardText(const char* text);

  void EndDrawing();

  bool WindowShouldClose();
  void PollEvents();
  void SetTargetFPS(unsigned int fps);
  float GetFrameTime();
  double GetTime();
  int GetScreenWidth();
  int GetScreenHeight();
  Vec2 GetMousePosition();
  int GetMouseX();
  int GetMouseY();
  bool IsKeyPressed(Key key);
  bool IsKeyDown(Key key);
  bool IsMouseButtonPressed(MouseButton button);
  bool IsMouseButtonDown(MouseButton button);
  bool IsMouseButtonReleased(MouseButton button);
  int GetCharPressed();
  const char* GetClipboardText();
  bool IsWindowReady();

  inline bool BeginDrawing(Color clear = Black) { return Device().BeginFrame(clear); }
  inline void Clear(Color color) { Device().Clear(color); }
  inline void DrawTriangle() { Device().DrawTriangle(); }
  inline void DrawRectangle(Rect rect, Color color) { Device().DrawRect(rect, color); }
  inline void DrawRectangleRec(Rect rect, Color color) { Device().DrawRect(rect, color); }
  inline void DrawRectangle(int x, int y, int width, int height, Color color)
  {
    Device().DrawRect({ (float)x, (float)y, (float)width, (float)height }, color);
  }
  inline void DrawRoundedRectangle(Rect rect, float radius, Color color)
  {
    Device().DrawRect(rect, color, radius * (rect.width < rect.height ? rect.width : rect.height) * 0.5f);
  }
  inline void DrawRoundedRectangleLines(Rect rect, float radius, float border, Color color)
  {
    Device().DrawRect(rect, color, radius * (rect.width < rect.height ? rect.width : rect.height) * 0.5f, border);
  }
  inline void DrawRectangleRounded(Rect rect, float radius, int, Color color)
  {
    DrawRoundedRectangle(rect, radius, color);
  }
  inline void DrawRectangleRoundedLinesEx(Rect rect, float radius, int, float border, Color color)
  {
    DrawRoundedRectangleLines(rect, radius, border, color);
  }
  inline void DrawLine(Vec2 from, Vec2 to, float thickness, Color color)
  {
    Device().DrawLine(from, to, thickness, color);
  }
  inline void DrawLine(float x1, float y1, float x2, float y2, Color color)
  {
    Device().DrawLine({ x1, y1 }, { x2, y2 }, 1.0f, color);
  }
  inline void DrawLineEx(Vec2 from, Vec2 to, float thickness, Color color)
  {
    Device().DrawLine(from, to, thickness, color);
  }
  inline void DrawTexture(Texture texture, Rect destination, Color tint = White)
  {
    Device().DrawTexture(texture,
      { 0.0f, 0.0f, (float)texture.width, (float)texture.height }, destination, tint);
  }
  inline void DrawTexture(Texture texture, float x, float y, Color tint)
  {
    DrawTexture(texture, { x, y, (float)texture.width, (float)texture.height }, tint);
  }
  inline void DrawTextureEx(Texture texture, Vec2 position, float rotation, float scale, Color tint = White)
  {
    const Rect destination{ position.x, position.y,
      (float)texture.width * scale, (float)texture.height * scale };
    Device().DrawTexturePro(texture,
      { 0.0f, 0.0f, (float)texture.width, (float)texture.height },
      destination, {}, rotation, tint);
  }
  inline void DrawTexturePro(Texture texture, Rect source, Rect destination, Color tint = White)
  { Device().DrawTexture(texture, source, destination, tint); }
  inline void DrawTexturePro(Texture texture, Rect source, Rect destination, Vec2 origin, float rotation, Color tint = White)
  { Device().DrawTexturePro(texture, source, destination, origin, rotation, tint); }
  inline void DrawText(const char* text, float x, float y, float size, Color color)
  {
    Device().DrawText(text, { x, y }, size, color);
  }
  inline void DrawTextEx(Font, const char* text, Vec2 position, float size, float spacing, Color color)
  {
    Device().DrawText(text, position, size, spacing, color);
  }
  inline void BeginScissorMode(int x, int y, int width, int height)
  {
    Device().PushScissor({ (float)x, (float)y, (float)width, (float)height });
  }
  inline void EndScissorMode() { Device().PopScissor(); }
  inline bool CheckCollisionPointRec(Vec2 point, Rect rect)
  {
    return point.x >= rect.x && point.x <= rect.x + rect.width &&
      point.y >= rect.y && point.y <= rect.y + rect.height;
  }
  inline Font GetFontDefault() { return {}; }
  inline Vec2 MeasureTextEx(Font, const char* text, float size, float spacing)
  {
    Vec2 measured = Device().MeasureText(text, size);
    std::size_t count = 0;
    if (text)
      for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p; ++p)
        if ((*p & 0xc0) != 0x80) ++count;
    if (count > 1) measured.x += spacing * (float)(count - 1);
    return measured;
  }
  inline int MeasureText(const char* text, int size)
  {
    return (int)Device().MeasureText(text, (float)size).x;
  }
}
