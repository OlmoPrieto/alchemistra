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
  void Shutdown();
  Texture LoadTexture(const std::string& path);
  Texture CreateTexture(const ImageData& image);
  void DestroyTexture(Texture& texture);
  void SetTextureFilter(Texture texture, Filter filter);
  void SetBlendMode(BlendMode mode);
  Shader LoadShader(const std::string& vertexSpirv, const std::string& fragmentSpirv);
  void UseShader(Shader shader);
  void SetUniform(Shader shader, const char* name, float value);
  void SetUniform(Shader shader, const char* name, const float* values, std::uint32_t count);
  void DestroyShader(Shader& shader);
  void SetClipboardText(const char* text);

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

  inline void BeginDrawing(Color clear = Black) { Device().BeginFrame(clear); }
  inline void EndDrawing() { Device().EndFrame(); }
  inline void DrawRectangle(Rect rect, Color color) { Device().DrawRect(rect, color); }
  inline void DrawRectangleRec(Rect rect, Color color) { Device().DrawRect(rect, color); }
  inline void DrawRectangle(int x, int y, int width, int height, Color color)
  {
    Device().DrawRect({ (float)x, (float)y, (float)width, (float)height }, color);
  }
  inline void DrawRoundedRectangle(Rect rect, float radius, Color color)
  {
    Device().DrawRect(rect, color, radius);
  }
  inline void DrawRoundedRectangleLines(Rect rect, float radius, float border, Color color)
  {
    Device().DrawRect(rect, color, radius, border);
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
  inline void DrawTexturePro(Texture texture, Rect source, Rect destination, Color tint = White)
  {
    Device().DrawTexture(texture, source, destination, tint);
  }
  inline void DrawText(const char* text, float x, float y, float size, Color color)
  {
    Device().DrawText(text, { x, y }, size, color);
  }
  inline void DrawTextEx(Font, const char* text, Vec2 position, float size, float spacing, Color color)
  {
    (void)spacing;
    Device().DrawText(text, position, size, color);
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
    if (text && *text) measured.x += spacing * (float)(std::char_traits<char>::length(text) - 1);
    return measured;
  }
  inline int MeasureText(const char* text, int size)
  {
    return (int)Device().MeasureText(text, (float)size).x;
  }
}
