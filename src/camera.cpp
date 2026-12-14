#include "camera.h"
#include "vector_math.h"
#include <optional>

namespace
{
  constexpr float charAspect = 2.2f;
}

std::optional<Vector2>
project(Vector3 vertex, float focal, int screenWidth, int screenHeight)
{
  if (vertex.z < 0.1f)
  {
    return std::nullopt;
  }
  Vector2 screenVert {0, 0};
  screenVert.x =
      (screenWidth / 2.0f) + (vertex.x / vertex.z * focal) * charAspect;
  screenVert.y = (screenHeight / 2.0f) - (vertex.y / vertex.z * focal);

  return screenVert;
}
