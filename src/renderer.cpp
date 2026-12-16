#include "renderer.h"
#include "mesh.h"
#include "vector_math.h"
#include <algorithm>
#include <cmath>
#include <string_view>

// file globals
namespace
{
  constexpr float charAspect = 2.2f;
  constexpr float ambientLight {0.1};
} // namespace

// CAMERA
#pragma region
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
#pragma endregion

// FRAMEBUFFER
#pragma region
Framebuffer makeFramebuffer(int width, int height)
{
  Framebuffer fb;
  fb.chars.width  = width;
  fb.chars.height = height;
  fb.depth.width  = width;
  fb.depth.height = height;
  fb.chars.cells.assign(width * height, ' ');
  fb.depth.cells.assign(width * height, std::numeric_limits<float>::infinity());
  return fb;
}

void clearFramebuffer(Framebuffer &fb)
{
  std::ranges::fill(fb.chars.cells, ' ');
  std::ranges::fill(fb.depth.cells, std::numeric_limits<float>::infinity());
}
#pragma endregion

// RASTERIZER
#pragma region

// cross product
// A -> starting point for both vectors
// B -> first endpoint
// P -> second endpoint
float edge(Vector3 A, Vector3 B, Vector3 P)
{
  // ignore Zs
  Vector2 ab {(B.x - A.x), (B.y - A.y)};
  Vector2 ap {(P.x - A.x), (P.y - A.y)};
  return (ab.x * ap.y) - (ab.y * ap.x);
}

char decideChar(const float brightness)
{
  // darkest is 0, brightest is 1
  std::string_view shades = " .:-=+*#%@";
  int count               = shades.size();
  int index               = std::lround(brightness * (count - 1));
  return shades[index];
}

void fillTriangle(Framebuffer &fb, Vector3 A, Vector3 B, Vector3 C, char ch)
{
  float area = edge(A, B, C);
  if (area == 0.0f)
    return;

  // make a square so we can conduct the edge test
  int minX = static_cast<int>(std::floor(std::min({A.x, B.x, C.x})));
  int maxX = static_cast<int>(std::ceil(std::max({A.x, B.x, C.x})));
  int minY = static_cast<int>(std::floor(std::min({A.y, B.y, C.y})));
  int maxY = static_cast<int>(std::ceil(std::max({A.y, B.y, C.y})));

  // so we dont accidentally grab something outside the screen grid
  minX = std::clamp(minX, 0, static_cast<int>(fb.chars.width));
  maxX = std::clamp(maxX, 0, static_cast<int>(fb.chars.width));
  minY = std::clamp(minY, 0, static_cast<int>(fb.chars.height));
  maxY = std::clamp(maxY, 0, static_cast<int>(fb.chars.height));

  float invArea = 1.0f / edge(A, B, C);

  // iterate and do the edge test
  for (int y = minY; y < maxY; y++)
  {
    for (int x = minX; x < maxX; x++)
    {
      Vector3 P {x + 0.5f, y + 0.5f, 0.0f};
      float wA    = edge(B, C, P) * invArea; // opposite of A
      float wB    = edge(C, A, P) * invArea; // opposite of B
      float wC    = edge(A, B, P) * invArea; // opposite of C
      float depth = wA * A.z + wB * B.z + wC * C.z;

      // DEPTH BUFFER LOGIC HERE
      if ((depth < fb.depth[x, y]) && wA >= 0 && wB >= 0 && wC >= 0)
      {
        fb.chars[x, y] = ch;
        fb.depth[x, y] = depth;
      }
    }
  }
}

void renderMesh(
    const Mesh &mesh, const Vector3 &light, const Camera &camera,
    Framebuffer &fb, const Transform transform)
{
  // store the projected and transformed points, cause rasterizer uses projected
  std::vector<std::optional<Vector3>> projectedPoints(mesh.verticies.size());
  std::vector<Vector3> transformedPoints(mesh.verticies.size());

  for (size_t i = 0; i < mesh.verticies.size(); i++)
  {
    // model space -> world space
    Vector3 world = modelToWorld(mesh.verticies[i], transform);

    // world space -> view space
    Vector3 view = worldToView(world, camera);

    // storing logic
    transformedPoints[i] = world;
    projectedPoints[i]   = project(view, camera, fb);
  }

  // read faces and rasterize
  for (size_t f = 0; f < mesh.faces.size(); f++)
  {
    const auto &face = mesh.faces[f];
    Vector3 A        = transformedPoints[face.v0];
    Vector3 B        = transformedPoints[face.v1];
    Vector3 C        = transformedPoints[face.v2];
    Vector3 N        = normalize(cross(C - B, A - B));

    // 0.1f is for ambient light, 0.9f scales the rest of it to 0.9
    float brightness = ambientLight + (1 - ambientLight) *
                                          std::clamp(dot(N, light), 0.0f, 1.0f);

    auto pA = projectedPoints[face.v0];
    auto pB = projectedPoints[face.v1];
    auto pC = projectedPoints[face.v2];

    if (!pA || !pB || !pC)
      continue;

    // BACKFACE CULLING
    if (edge(*pA, *pB, *pC) <= 0)
      continue;

    fillTriangle(fb, *pA, *pB, *pC, decideChar(brightness));
  }
}
#pragma endregion
