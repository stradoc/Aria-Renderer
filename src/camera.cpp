#include "camera.h"
#include "vector_math.h"
#include <cmath>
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

float rotateX_xyz(Vector3 point, float A, float B, float C)
{
  return (
      point.x * cos(B) * cos(C) +
      point.y * (sin(A) * sin(B) * cos(C) + cos(A) * sin(C)) +
      point.z * (sin(A) * sin(C) - cos(A) * sin(B) * cos(C)));
}

float rotateY_xyz(Vector3 point, float A, float B, float C)
{
  return (
      -point.x * cos(B) * sin(C) + // SIN(C) SHOULD BE SECOND
      point.y * (cos(A) * cos(C) - sin(A) * sin(B) * sin(C)) +
      point.z * (cos(A) * sin(B) * sin(C) + sin(A) * cos(C)));
}

float rotateZ_xyz(Vector3 point, float A, float B)
{
  return (
      point.x * sin(B) - point.y * sin(A) * cos(B) + point.z * cos(A) * cos(B));
}
