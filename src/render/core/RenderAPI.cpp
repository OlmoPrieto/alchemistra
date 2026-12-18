#include "render/RenderAPI.h"

#include <limits>

namespace render
{
  namespace
  {
    // Tracks facade lifecycle separately from device ownership and prevents nested frame submission.
    bool s_bInitialized = false;
    bool s_bFrameOpen = false;
    Backend s_eSelectedBackend = Backend::Vulkan;
#ifdef __ANDROID__
    ::android_app *s_pAndroidApp = nullptr;
#endif
#if defined(__APPLE__) && defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE
    void *s_pIOSMetalView = nullptr;
#endif
  }

  void SelectBackend(Backend eBackend)
  {
    s_eSelectedBackend = eBackend;
  }

  Backend GetSelectedBackend()
  {
    return s_eSelectedBackend;
  }

  bool InitializeSelected(const WindowDesc &oWindowDesc)
  {
    return Initialize(oWindowDesc, s_eSelectedBackend);
  }

  bool Initialize(const WindowDesc &oWindowDesc, Backend eBackend)
  {
    if (s_bInitialized)
      Shutdown();
    std::unique_ptr<IRenderDevice> spDevice;
    switch (eBackend)
    {
    case Backend::Raylib:
      spDevice = CreateRaylibDevice();
      break;
    case Backend::Vulkan:
      spDevice = CreateVulkanDevice();
      break;
    case Backend::Metal:
      spDevice = CreateMetalDevice();
      break;
    case Backend::Headless:
      spDevice = CreateHeadlessDevice();
      break;
    default:
      return false;
    }
    if (!spDevice || !spDevice->Initialize(oWindowDesc))
      return false;
    SetDevice(std::move(spDevice));
    s_bInitialized = true;
    s_bFrameOpen = false;
    return true;
  }

  void Shutdown()
  {
    if (s_bInitialized)
      Device().Shutdown();
    SetDevice(nullptr);
    s_bInitialized = false;
    s_bFrameOpen = false;
  }

  bool BeginDrawing(Color oClear)
  {
    if (!s_bInitialized || s_bFrameOpen)
      return false;
    s_bFrameOpen = Device().BeginFrame(oClear);
    return s_bFrameOpen;
  }

  Texture LoadTexture(const std::string &sPath)
  {
    ImageData oImage = LoadImage(sPath);
    if (oImage.width <= 0 || oImage.height <= 0)
      return {};
    Texture oTexture = Device().CreateTexture(oImage);
    return oTexture;
  }
  Texture CreateTexture(const ImageData &oImage)
  {
    return Device().CreateTexture(oImage);
  }
  Texture LoadTextureFromImage(const ImageData &oImage)
  {
    return CreateTexture(oImage);
  }
  ImageData GenImageColor(int iWidth, int iHeight, Color oColor)
  {
    ImageData oImage;
    if (iWidth <= 0 || iHeight <= 0)
      return oImage;
    const std::size_t uWidth = (std::size_t)iWidth;
    const std::size_t uHeight = (std::size_t)iHeight;
    if (uWidth > std::numeric_limits<std::size_t>::max() / 4 / uHeight)
      return oImage;
    oImage.width = iWidth;
    oImage.height = iHeight;
    oImage.rgba.resize(uWidth * uHeight * 4);
    for (size_t i = 0; i < oImage.rgba.size(); i += 4)
    {
      oImage.rgba[i] = oColor.r;
      oImage.rgba[i + 1] = oColor.g;
      oImage.rgba[i + 2] = oColor.b;
      oImage.rgba[i + 3] = oColor.a;
    }
    return oImage;
  }
  void DestroyTexture(Texture &oTexture)
  {
    if (oTexture)
      Device().DestroyTexture(oTexture);
    oTexture = {};
  }
  void UnloadTexture(Texture &oTexture)
  {
    DestroyTexture(oTexture);
  }
  RenderTexture LoadRenderTexture(int iWidth, int iHeight)
  {
    return Device().CreateRenderTexture(iWidth, iHeight);
  }
  void UnloadRenderTexture(RenderTexture &oTarget)
  {
    if (oTarget)
      Device().DestroyRenderTexture(oTarget);
    oTarget = {};
  }
  void BeginTextureMode(RenderTexture oTarget)
  {
    Device().BeginRenderTexture(oTarget);
  }
  void EndTextureMode()
  {
    Device().EndRenderTexture();
  }
  void ClearBackground(Color oColor)
  {
    Device().Clear(oColor);
  }
  void SetTextureFilter(Texture oTexture, Filter eFilter)
  {
    Device().SetTextureFilter(oTexture, eFilter);
  }
  void SetBlendMode(BlendMode eMode)
  {
    Device().SetBlendMode(eMode);
  }
  Shader LoadShader(const std::string &sVertexSpirv, const std::string &sFragmentSpirv)
  {
    return Device().LoadShader(sVertexSpirv, sFragmentSpirv);
  }
  void UseShader(Shader oShader)
  {
    Device().UseShader(oShader);
  }
  void SetUniform(Shader oShader, const char *pName, float fValue)
  {
    Device().SetUniform(oShader, pName, fValue);
  }
  void SetUniform(Shader oShader, const char *pName, const float *afValues, std::uint32_t uCount)
  {
    Device().SetUniform(oShader, pName, afValues, uCount);
  }
  void DestroyShader(Shader &oShader)
  {
    if (oShader)
      Device().DestroyShader(oShader);
    oShader = {};
  }
  void SetClipboardText(const char *pText)
  {
    Device().SetClipboardText(pText);
  }

  void EndDrawing()
  {
    if (!s_bInitialized || !s_bFrameOpen)
      return;
    Device().EndFrame();
    s_bFrameOpen = false;
  }
  bool WindowShouldClose()
  {
    return !s_bInitialized || Device().WindowShouldClose();
  }
  void PollEvents()
  {
    if (s_bInitialized)
      Device().PollEvents();
  }
  void SetTargetFPS(unsigned int uFps)
  {
    if (s_bInitialized)
      Device().SetTargetFPS(uFps);
  }
  float GetFrameTime()
  {
    return s_bInitialized ? Device().GetFrameTime() : 0.0f;
  }
  double GetTime()
  {
    return s_bInitialized ? Device().GetTime() : 0.0;
  }
  int GetScreenWidth()
  {
    return s_bInitialized ? Device().GetScreenWidth() : 0;
  }
  int GetScreenHeight()
  {
    return s_bInitialized ? Device().GetScreenHeight() : 0;
  }
  Vec2 GetMousePosition()
  {
    return s_bInitialized ? Device().GetMousePosition() : Vec2{};
  }
  int GetMouseX()
  {
    return (int)GetMousePosition().x;
  }
  int GetMouseY()
  {
    return (int)GetMousePosition().y;
  }
  bool IsKeyPressed(Key eKey)
  {
    return s_bInitialized && Device().IsKeyPressed(eKey);
  }
  bool IsKeyDown(Key eKey)
  {
    return s_bInitialized && Device().IsKeyDown(eKey);
  }
  bool IsMouseButtonPressed(MouseButton eButton)
  {
    return s_bInitialized && Device().IsMouseButtonPressed(eButton);
  }
  bool IsMouseButtonDown(MouseButton eButton)
  {
    return s_bInitialized && Device().IsMouseButtonDown(eButton);
  }
  bool IsMouseButtonReleased(MouseButton eButton)
  {
    return s_bInitialized && Device().IsMouseButtonReleased(eButton);
  }
  int GetCharPressed()
  {
    return s_bInitialized ? Device().GetCharPressed() : 0;
  }
  const char *GetClipboardText()
  {
    return s_bInitialized ? Device().GetClipboardText() : "";
  }
  bool IsWindowReady()
  {
    return s_bInitialized;
  }
#ifdef __ANDROID__
  void SetAndroidApp(::android_app *pApp)
  {
    s_pAndroidApp = pApp;
  }
  ::android_app *GetAndroidApp()
  {
    return s_pAndroidApp;
  }
#endif
#if defined(__APPLE__) && defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE
  void SetIOSMetalView(void *pView)
  {
    s_pIOSMetalView = pView;
  }
  void *GetIOSMetalView()
  {
    return s_pIOSMetalView;
  }
#endif
} // namespace render
