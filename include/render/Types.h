#pragma once

#include <cstdint>

namespace render
{
  struct Color
  {
    std::uint8_t r = 255;
    std::uint8_t g = 255;
    std::uint8_t b = 255;
    std::uint8_t a = 255;
  };

  struct Vec2
  {
    float x = 0.0f;
    float y = 0.0f;
  };

  struct Rect
  {
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
  };

  struct Texture
  {
    std::uint64_t id = 0;
    int width = 0;
    int height = 0;
    explicit operator bool() const { return id != 0; }
  };

  struct Font
  {
    float baseSize = 10.0f;
  };

  struct WindowDesc
  {
    int width = 800;
    int height = 600;
    const char* title = "alchemistra";
    bool resizable = true;
    bool validation = false;
  };

  enum class Backend : std::uint8_t { Vulkan, Metal, Headless };
  enum class BlendMode : std::uint8_t { Alpha, Additive, Opaque };
  enum class Filter : std::uint8_t { Nearest, Linear };
  enum class Key : std::uint8_t
  {
    Escape, Left, Right, Backspace, Delete, LeftControl, RightControl, V, R, P,
    Count
  };
  enum class MouseButton : std::uint8_t { Left, Right, Middle, Count };

  inline constexpr Color White{ 255, 255, 255, 255 };
  inline constexpr Color Black{ 0, 0, 0, 255 };
  inline constexpr Color SkyBlue{ 102, 191, 255, 255 };
}
