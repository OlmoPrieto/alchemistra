#include <iostream>
#include <cstring>
#include <filesystem>
#include "render/RenderAPI.h"
#include "game/game_manager.h"

namespace
{
  int RunRendererSmokeTest()
  {
    render::WindowDesc desc{ 640, 480, "Alchemistra - render API smoke test", true, false };
    if (!render::Initialize(desc)) return 1;

    render::RenderTexture target = render::LoadRenderTexture(192, 128);
    render::Texture image = render::LoadTexture("assets/triangle.png");
    render::ImageData pixels = render::GenImageColor(2, 2, render::Purple);
    render::Texture generated = render::LoadTextureFromImage(pixels);
    render::UnloadImage(pixels);
    render::SetTextureFilter(generated, render::TEXTURE_FILTER_POINT);
    render::Shader shader = render::LoadShader("shaders/sprite.vert.spv", "shaders/sprite.frag.spv");
    const float tint[4] = { 1.0f, 0.75f, 0.75f, 1.0f };
    render::SetUniform(shader, "user0", tint, 4);

    if (!target || !image || !generated || !shader)
    {
      render::UnloadRenderTexture(target);
      render::UnloadTexture(image);
      render::UnloadTexture(generated);
      render::DestroyShader(shader);
      render::Shutdown();
      return 2;
    }

    render::BeginTextureMode(target);
    render::ClearBackground(render::BLACK);
    render::DrawRectangle(4, 4, 184, 120, { 35, 44, 58, 255 });
    render::DrawRectangleRounded({ 12, 12, 64, 40 }, 0.3f, 8, render::GREEN);
    render::DrawRectangleRoundedLinesEx({ 80, 12, 96, 40 }, 0.2f, 8, 2.0f, render::YELLOW);
    render::DrawLineEx({ 8, 68 }, { 184, 68 }, 3.0f, render::WHITE);
    render::BeginScissorMode(8, 76, 80, 34);
    render::DrawTexture(image, 12.0f, 76.0f, render::WHITE);
    render::DrawText("VULKAN API", 70, 80, 12, render::WHITE);
    render::EndScissorMode();
    render::EndTextureMode();

    render::PollEvents();
    if (render::BeginDrawing(render::BLACK))
    {
      render::UseShader(shader);
      render::DrawTexturePro(target.texture, { 0, 0, 192, -128 }, { 8, 8, 384, 256 }, { 0, 0 }, 0, render::WHITE);
      render::DrawTexturePro(generated, { 0, 0, 2, 2 }, { 430, 20, 64, 64 }, { 32, 32 }, 15, render::WHITE);
      render::DrawTextEx(render::GetFontDefault(), "TEXT AND SPRITES", { 24, 284 }, 22, 2, render::WHITE);
      render::UseShader({});
      render::DrawLine({ 16, 320 }, { 200, 320 }, 1.0f, render::SKYBLUE);
      render::EndDrawing();
    }

    (void)render::MeasureTextEx(render::GetFontDefault(), "measure", 14, 1);
    (void)render::GetScreenWidth();
    (void)render::GetScreenHeight();
    (void)render::GetMousePosition();
    (void)render::IsKeyPressed(render::KEY_ESCAPE);
    (void)render::IsMouseButtonDown(render::MOUSE_BUTTON_LEFT);
    (void)render::GetTime();
    render::DestroyShader(shader);
    render::UnloadRenderTexture(target);
    render::UnloadTexture(image);
    render::UnloadTexture(generated);
    render::Shutdown();
    return 0;
  }

  int RunGameRendererSmokeTest()
  {
    std::filesystem::path root = std::filesystem::current_path();
    while (root.filename() == "Debug" || root.filename() == "Release" || root.filename() == "build" ||
      root.filename() == "win" || root.filename() == "bin" || root.filename() == "x64" || root.filename() == "x86")
      root = root.parent_path();
    std::filesystem::current_path(root);
    CGameManager& game = CGameManager::GetInstance();
    game.Init();
    render::PollEvents();
    game.Loop();
    game.Destroy();
    render::Shutdown();
    return 0;
  }

  void SetProjectWorkingDirectory()
  {
    std::filesystem::path root = std::filesystem::current_path();
    while (root.filename() == "Debug" || root.filename() == "Release" || root.filename() == "build" ||
      root.filename() == "win" || root.filename() == "bin" || root.filename() == "x64" || root.filename() == "x86")
      root = root.parent_path();
    std::filesystem::current_path(root);
  }

  int RunGame()
  {
    SetProjectWorkingDirectory();
    CGameManager& game = CGameManager::GetInstance();
    game.Init();
    while (!game.WantClose() && !render::WindowShouldClose())
    {
      render::PollEvents();
      game.Loop();
    }
    game.Destroy();
    render::Shutdown();
    return 0;
  }

  int RunRendererDemo()
  {
    std::cerr << "[renderer-demo] starting; cwd=" << std::filesystem::current_path().string() << '\n';
    render::WindowDesc desc{ 960, 600, "Alchemistra - Vulkan renderer demo", true, false };
    std::cerr << "[renderer-demo] initializing Vulkan window...\n";
    if (!render::Initialize(desc))
    {
      std::cerr << "[renderer-demo] renderer::Initialize failed\n";
      return 1;
    }
    std::cerr << "[renderer-demo] Vulkan initialized; screen=" << render::GetScreenWidth()
      << 'x' << render::GetScreenHeight() << '\n';

    render::Texture image = render::LoadTexture("assets/triangle.png");
    std::cerr << "[renderer-demo] texture load: id=" << image.id << " size="
      << image.width << 'x' << image.height << '\n';
    if (!image)
    {
      std::cerr << "[renderer-demo] texture load failed; check cwd/assets/triangle.png\n";
      render::Shutdown();
      return 2;
    }

    bool reportedFrame = false;
    while (!render::WindowShouldClose())
    {
      render::PollEvents();
      const bool began = render::BeginDrawing({ 20, 24, 34, 255 });
      if (!reportedFrame)
        std::cerr << "[renderer-demo] first BeginDrawing=" << (began ? "true" : "false") << '\n';
      if (began)
      {
        render::DrawText("VULKAN 2D RENDERER", 32, 28, 24, render::WHITE);
        render::DrawRectangleRounded({ 32, 80, 896, 440 }, 0.035f, 8, { 35, 44, 58, 255 });
        render::DrawTextureEx(image, { 300, 150 }, 0.0f, 3.0f, render::WHITE);
        render::DrawText("Close this window to exit", 32, 550, 16, render::SKYBLUE);
        if (!reportedFrame)
          std::cerr << "[renderer-demo] queued title, panel, texture and footer; calling EndDrawing\n";
        render::EndDrawing();
        if (!reportedFrame)
        {
          std::cerr << "[renderer-demo] first EndDrawing returned\n";
          reportedFrame = true;
        }
      }
    }

    std::cerr << "[renderer-demo] window closed; unloading resources\n";
    render::UnloadTexture(image);
    render::Shutdown();
    return 0;
  }
}

int main(int argc, char** argv)
{
  if (argc > 1 && std::strcmp(argv[1], "--render-smoke") == 0)
    return RunRendererSmokeTest();
  if (argc > 1 && std::strcmp(argv[1], "--game-render-smoke") == 0)
    return RunGameRendererSmokeTest();
  if (argc > 1 && std::strcmp(argv[1], "--play") == 0)
    return RunGame();
  if (argc > 1 && std::strcmp(argv[1], "--renderer-demo") == 0)
    return RunRendererDemo();
  (void)argc;
  (void)argv;

  render::WindowDesc window;
  window.width = 1280;
  window.height = 720;
  window.title = "Alchemistra - Vulkan triangle";

  if (!render::Initialize(window, render::Backend::Vulkan))
  {
    std::cerr << "Could not initialize the Vulkan renderer. See the diagnostic above.\n";
    return 1;
  }

  while (!render::WindowShouldClose())
  {
    render::PollEvents();
    if (render::BeginDrawing({ 20, 24, 34, 255 }))
    {
      render::DrawTriangle();
      render::EndDrawing();
    }
  }

  render::Shutdown();
  return 0;

  /* The Raylib game loop is temporarily disabled while validating Vulkan.
#ifndef __ANDROID__
  // Fix working directory
  std::filesystem::path oCurrentPath = std::filesystem::current_path();
  bool bAnotherFolder = true;
  while (bAnotherFolder)
  {
    std::string sCurrentFolderName = oCurrentPath.filename().string();
    std::transform(sCurrentFolderName.begin(), sCurrentFolderName.end(), sCurrentFolderName.begin(), ::tolower);
    if (sCurrentFolderName == "debug" || sCurrentFolderName == "release" ||
        sCurrentFolderName == "build" || sCurrentFolderName == "win" ||
        sCurrentFolderName == "bin"   || sCurrentFolderName == "x64" ||
        sCurrentFolderName == "x86")
    {
      oCurrentPath = oCurrentPath.parent_path();
    }
    else
    {
      bAnotherFolder = false;
    }
  }
  std::filesystem::current_path(oCurrentPath);

  CGameManager& oGameManager = CGameManager::GetInstance();
  oGameManager.Init();

  while (oGameManager.WantClose() == false)
  {
    oGameManager.Loop();
  }

  oGameManager.Destroy();
#else
  (void)argc;
  (void)argv;

  CGameManager& oGameManager = CGameManager::GetInstance();
  oGameManager.Init();

  while (oGameManager.WantClose() == false)
  {
    oGameManager.Loop();
  }

  oGameManager.Destroy();
#endif

  return 0;
  */
}
