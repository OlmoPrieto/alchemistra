#pragma once

#include "render/Types.h"

#include <string>

namespace render
{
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
}
