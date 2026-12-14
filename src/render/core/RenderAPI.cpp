#include "render/RenderAPI.h"

#include <algorithm>
#include <stdexcept>

namespace render
{
  namespace
  {
    bool s_initialized = false;
  }

  bool Initialize(const WindowDesc& desc, Backend backend)
  {
    if (s_initialized) Shutdown();
    std::unique_ptr<IRenderDevice> device;
    switch (backend)
    {
      case Backend::Vulkan: device = CreateVulkanDevice(); break;
      case Backend::Metal: device = CreateMetalDevice(); break;
      case Backend::Headless: device = CreateHeadlessDevice(); break;
      default: return false;
    }
    if (!device || !device->Initialize(desc)) return false;
    SetDevice(std::move(device));
    s_initialized = true;
    return true;
  }

  void Shutdown()
  {
    if (s_initialized) Device().Shutdown();
    SetDevice(nullptr);
    s_initialized = false;
  }

  Texture LoadTexture(const std::string& path)
  {
    ImageData image = LoadImage(path);
    if (image.width <= 0 || image.height <= 0) return {};
    Texture texture = Device().CreateTexture(image);
    return texture;
  }
  Texture CreateTexture(const ImageData& image) { return Device().CreateTexture(image); }
  Texture LoadTextureFromImage(const ImageData& image) { return CreateTexture(image); }
  ImageData GenImageColor(int width, int height, Color color)
  {
    ImageData image;
    if (width <= 0 || height <= 0) return image;
    image.width = width;
    image.height = height;
    image.rgba.resize((size_t)width * (size_t)height * 4);
    for (size_t i = 0; i < image.rgba.size(); i += 4)
    {
      image.rgba[i] = color.r;
      image.rgba[i + 1] = color.g;
      image.rgba[i + 2] = color.b;
      image.rgba[i + 3] = color.a;
    }
    return image;
  }
  void DestroyTexture(Texture& texture)
  {
    if (texture) Device().DestroyTexture(texture);
    texture = {};
  }
  void UnloadTexture(Texture& texture) { DestroyTexture(texture); }
  RenderTexture LoadRenderTexture(int width, int height) { return Device().CreateRenderTexture(width, height); }
  void UnloadRenderTexture(RenderTexture& target)
  {
    if (target) Device().DestroyRenderTexture(target);
    target = {};
  }
  void BeginTextureMode(RenderTexture target) { Device().BeginRenderTexture(target); }
  void EndTextureMode() { Device().EndRenderTexture(); }
  void ClearBackground(Color color) { Device().Clear(color); }
  void SetTextureFilter(Texture texture, Filter filter) { Device().SetTextureFilter(texture, filter); }
  void SetBlendMode(BlendMode mode) { Device().SetBlendMode(mode); }
  Shader LoadShader(const std::string& vertexSpirv, const std::string& fragmentSpirv)
  { return Device().LoadShader(vertexSpirv, fragmentSpirv); }
  void UseShader(Shader shader) { Device().UseShader(shader); }
  void SetUniform(Shader shader, const char* name, float value) { Device().SetUniform(shader, name, value); }
  void SetUniform(Shader shader, const char* name, const float* values, std::uint32_t count)
  { Device().SetUniform(shader, name, values, count); }
  void DestroyShader(Shader& shader)
  {
    if (shader) Device().DestroyShader(shader);
    shader = {};
  }
  void SetClipboardText(const char* text) { Device().SetClipboardText(text); }

  void EndDrawing() { Device().EndFrame(); }
  bool WindowShouldClose() { return !s_initialized || Device().WindowShouldClose(); }
  void PollEvents() { if (s_initialized) Device().PollEvents(); }
  void SetTargetFPS(unsigned int fps) { if (s_initialized) Device().SetTargetFPS(fps); }
  float GetFrameTime() { return s_initialized ? Device().GetFrameTime() : 0.0f; }
  double GetTime() { return s_initialized ? Device().GetTime() : 0.0; }
  int GetScreenWidth() { return s_initialized ? Device().GetScreenWidth() : 0; }
  int GetScreenHeight() { return s_initialized ? Device().GetScreenHeight() : 0; }
  Vec2 GetMousePosition() { return s_initialized ? Device().GetMousePosition() : Vec2{}; }
  int GetMouseX() { return (int)GetMousePosition().x; }
  int GetMouseY() { return (int)GetMousePosition().y; }
  bool IsKeyPressed(Key key) { return s_initialized && Device().IsKeyPressed(key); }
  bool IsKeyDown(Key key) { return s_initialized && Device().IsKeyDown(key); }
  bool IsMouseButtonPressed(MouseButton button) { return s_initialized && Device().IsMouseButtonPressed(button); }
  bool IsMouseButtonDown(MouseButton button) { return s_initialized && Device().IsMouseButtonDown(button); }
  bool IsMouseButtonReleased(MouseButton button) { return s_initialized && Device().IsMouseButtonReleased(button); }
  int GetCharPressed() { return s_initialized ? Device().GetCharPressed() : 0; }
  const char* GetClipboardText() { return s_initialized ? Device().GetClipboardText() : ""; }
  bool IsWindowReady() { return s_initialized; }
}
