#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace render
{
  struct Shader
  {
    std::uint64_t id = 0;
    explicit operator bool() const { return id != 0; }
  };

  Shader LoadShader(const std::string& vertexSpirv, const std::string& fragmentSpirv);
  void UseShader(Shader shader);
  void SetUniform(Shader shader, const char* name, float value);
  void SetUniform(Shader shader, const char* name, const float* values, std::uint32_t count);
  void DestroyShader(Shader& shader);
}
