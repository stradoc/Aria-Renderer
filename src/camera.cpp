#include "camera.h"
#include "framebuffer.h"
#include "vector_math.h"
#include <cmath>
#include <optional>

namespace
{
  constexpr float charAspect = 2.2f;
}

std::optional<Vector3>
project(Vector3 vertex, const Camera &camera, const Framebuffer &fb)
{
  // if the vertex is behind the camera
  if (vertex.z < 0.1f)
  {
    return std::nullopt;
  }

  return Vector3 {
      (fb.chars.width / 2.0f) +
          (vertex.x / vertex.z * camera.focal) * charAspect,
      (fb.chars.height / 2.0f) - (vertex.y / vertex.z * camera.focal),
      vertex.z};
}

Vector3 rotateX(Vector3 vertex, float theta)
{
  float newX = vertex.x;
  float newY = vertex.y * cos(theta) + vertex.z * -sin(theta);
  float newZ = vertex.y * sin(theta) + vertex.z * cos(theta);
  return Vector3 {newX, newY, newZ};
}

Vector3 rotateY(Vector3 vertex, float theta)
{
  float newX = vertex.x * cos(theta) + vertex.z * sin(theta);
  float newY = vertex.y;
  float newZ = vertex.x * -sin(theta) + vertex.z * cos(theta);
  return Vector3 {newX, newY, newZ};
}

Vector3 rotateZ(Vector3 vertex, float theta)
{
  float newX = vertex.x * cos(theta) - vertex.y * sin(theta);
  float newY = vertex.x * sin(theta) + vertex.y * cos(theta);
  float newZ = vertex.z;
  return {newX, newY, newZ};
}

Vector3 modelToWorld(Vector3 vertex, const Transform &transform)
{
  // roll -> pitch -> yaw -> translate
  Vector3 result = rotateZ(vertex, transform.rotation.z);
  result         = rotateX(result, transform.rotation.x);
  result         = rotateY(result, transform.rotation.y);

  return result + transform.position;
}

Vector3 worldToView(Vector3 vertex, const Camera &camera)
{
  // translate -> yaw -> pitch -> roll
  Vector3 result {vertex - camera.position};
  result = rotateY(result, -camera.yaw);
  result = rotateX(result, -camera.pitch);
  result = rotateZ(result, -camera.roll);

  return result;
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
      -point.x * cos(B) * sin(C) +
      point.y * (cos(A) * cos(C) - sin(A) * sin(B) * sin(C)) +
      point.z * (cos(A) * sin(B) * sin(C) + sin(A) * cos(C)));
}

float rotateZ_xyz(Vector3 point, float A, float B)
{
  return (
      point.x * sin(B) - point.y * sin(A) * cos(B) + point.z * cos(A) * cos(B));
}
