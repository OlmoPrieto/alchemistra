#include "render/RenderAPI.h"

#include <chrono>
#include <thread>

namespace render
{
  namespace
  {
    bool s_initialized = false;
    unsigned int s_targetFps = 0;
    auto s_frameStart = std::chrono::steady_clock::now();
    float s_frameTime = 1.0f / 60.0f;
  }

  bool Initialize(const WindowDesc& desc, Backend backend)
  {
    std::unique_ptr<IRenderDevice> device;
    switch (backend)
    {
      case Backend::Vulkan: device = CreateVulkanDevice(); break;
      case Backend::Metal: device = CreateMetalDevice(); break;
      case Backend::Headless: device = CreateHeadlessDevice(); break;
    }
    if (!device || !device->Initialize(desc)) return false;
    SetDevice(std::move(device));
    s_initialized = true;
    s_frameStart = std::chrono::steady_clock::now();
    return true;
  }

  void Shutdown()
  {
    if (s_initialized) Device().Shutdown();
    SetDevice(nullptr);
    s_initialized = false;
  }

  Texture LoadTexture(const std::string&) { return {}; }
  Texture CreateTexture(const ImageData& image) { return Device().CreateTexture(image); }
  void DestroyTexture(Texture& texture) { Device().DestroyTexture(texture); texture = {}; }
  void SetTextureFilter(Texture, Filter) {}
  void SetBlendMode(BlendMode mode) { Device().SetBlendMode(mode); }
  Shader LoadShader(const std::string&, const std::string&) { return {}; }
  void UseShader(Shader) {}
  void SetUniform(Shader, const char*, float) {}
  void SetUniform(Shader, const char*, const float*, std::uint32_t) {}
  void DestroyShader(Shader& shader) { shader = {}; }

  bool WindowShouldClose() { return !s_initialized; }
  void PollEvents() {}
  void SetTargetFPS(unsigned int fps) { s_targetFps = fps; }
  float GetFrameTime() { return s_frameTime; }
  double GetTime()
  {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
  }
  int GetScreenWidth() { return 800; }
  int GetScreenHeight() { return 600; }
  Vec2 GetMousePosition() { return {}; }
  int GetMouseX() { return (int)GetMousePosition().x; }
  int GetMouseY() { return (int)GetMousePosition().y; }
  bool IsKeyPressed(Key) { return false; }
  bool IsKeyDown(Key) { return false; }
  bool IsMouseButtonPressed(MouseButton) { return false; }
  bool IsMouseButtonDown(MouseButton) { return false; }
  bool IsMouseButtonReleased(MouseButton) { return false; }
  int GetCharPressed() { return 0; }
  const char* GetClipboardText() { return ""; }
  bool IsWindowReady() { return s_initialized; }
}
