#include "raster.h"
#include "camera.h"
#include "framebuffer.h"
#include "mesh.h"
#include "vector_math.h"
#include <algorithm>
#include <cmath>
#include <string_view>

// cross product
// A -> starting point for both vectors
// B -> first endpoint
// P  -> second endpoint
float edge(Vector2 A, Vector2 B, Vector2 P)
{
  Vector2 ab {(B.x - A.x), (B.y - A.y)};
  Vector2 ap {(P.x - A.x), (P.y - A.y)};
  return (ab.x * ap.y) - (ab.y * ap.x);
}

// read left to right A x B
Vector3 cross(Vector3 A, Vector3 B)
{
  Vector3 result;
  result.x = (A.y * B.z) - (B.y * A.z);
  result.y = -((A.x * B.z) - (B.x * A.z));
  result.z = (A.x * B.y) - (A.y * B.x);
  return result;
}

Vector3 normalizeVector(Vector3 A)
{
  Vector3 result;
  float magnitude = std::sqrt(A.x * A.x + A.y * A.y + A.z * A.z);
  result.x        = A.x / magnitude;
  result.y        = A.y / magnitude;
  result.z        = A.z / magnitude;
  return result;
}

char decideChar(const Vector3 &position)
{
  std::string_view shades = "@$%#+=-:. ";
  int index               = static_cast<int>(position.z / 5);
  index = std::clamp(index, 0, static_cast<int>(shades.size()) - 1);
  return shades[index];
}

void fillTriangle(Grid &grid, Vector2 A, Vector2 B, Vector2 C, char ch)
{
  // make a square so we can conduct the edge test
  int minX = static_cast<int>(std::floor(std::min({A.x, B.x, C.x})));
  int maxX = static_cast<int>(std::ceil(std::max({A.x, B.x, C.x})));
  int minY = static_cast<int>(std::floor(std::min({A.y, B.y, C.y})));
  int maxY = static_cast<int>(std::ceil(std::max({A.y, B.y, C.y})));

  // so we dont accidentally grab something outside the screen grid
  minX = std::clamp(minX, 0, static_cast<int>(grid[0].size()));
  maxX = std::clamp(maxX, 0, static_cast<int>(grid[0].size()));
  minY = std::clamp(minY, 0, static_cast<int>(grid.size()));
  maxY = std::clamp(maxY, 0, static_cast<int>(grid.size()));

  // iterate and do the edge test
  for (int i = minY; i < maxY; i++)
  {
    for (int j = minX; j < maxX; j++)
    {
      Vector2 P {j + 0.5f, i + 0.5f};
      float e0 = edge(A, B, P);
      float e1 = edge(B, C, P);
      float e2 = edge(C, A, P);
      if ((e0 >= 0 && e1 >= 0 && e2 >= 0) || (e0 <= 0 && e1 <= 0 && e2 <= 0))
      {
        grid[i][j] = ch;
      }
    }
  }
}

void renderMesh(
    const Mesh &mesh, Grid &map, float focal, float distance, int screenWidth,
    int screenHeight)
{
  // store the projected points, cause the rasterizer uses projected
  std::vector<std::optional<Vector2>> projectedPoints(mesh.verticies.size());

  for (size_t i = 0; i < mesh.verticies.size(); i++)
  {
    Vector3 v = mesh.verticies[i];
    v.z += distance;
    projectedPoints[i] = project(v, focal, screenWidth, screenHeight);
  }
  // read faces and rasterize
  for (size_t f = 0; f < mesh.faces.size(); f++)
  {
    const auto &face = mesh.faces[f];

    auto pA = projectedPoints[face.v0];
    auto pB = projectedPoints[face.v1];
    auto pC = projectedPoints[face.v2];

    if (!pA || !pB || !pC)
      continue;

    if (edge(*pA, *pB, *pC) <= 0)
      continue;

    fillTriangle(map, *pA, *pB, *pC, '#');
  }
}
