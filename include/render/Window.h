#pragma once

#include "render/Types.h"

#include <string>

#ifdef __ANDROID__
struct android_app;
#endif

namespace render
{
  bool WindowShouldClose();
  void PollEvents();
  void SetTargetFPS(unsigned int uFps);
  float GetFrameTime();
  double GetTime();
  int GetScreenWidth();
  int GetScreenHeight();
  Vec2 GetMousePosition();
  int GetMouseX();
  int GetMouseY();
  bool IsKeyPressed(Key eKey);
  bool IsKeyDown(Key eKey);
  bool IsMouseButtonPressed(MouseButton eButton);
  bool IsMouseButtonDown(MouseButton eButton);
  bool IsMouseButtonReleased(MouseButton eButton);
  int GetCharPressed();
  const char *GetClipboardText();
  bool IsWindowReady();
#ifdef __ANDROID__
  void SetAndroidApp(::android_app *pApp);
  ::android_app *GetAndroidApp();
#endif
} // namespace render
