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

char decideChar(const float brightness)
{
  // darkest is 0, brightest is 1
  std::string_view shades = " .'`^\",:;Il!i><~+_-?][}{1)(|\\/"
                            "tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
  int count               = shades.size();
  int index               = std::lround(brightness * (count - 1));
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
    const Mesh &mesh, const Vector3 &light, Grid &map, float focal,
    Transform transform, int screenWidth, int screenHeight)
{
  // store the projected and transformed points, cause rasterizer uses projected
  std::vector<std::optional<Vector2>> projectedPoints(mesh.verticies.size());
  std::vector<Vector3> transformedPoints(mesh.verticies.size());

  for (size_t i = 0; i < mesh.verticies.size(); i++)
  {
    // copy and transform logic
    Vector3 v = mesh.verticies[i];
    // shorter name for readability
    const Vector3 &r = transform.rotation;

    // do it all at once, cause the calculations rely on the previous
    float newX = rotateX_xyz(v, r.x, r.y, r.z);
    float newY = rotateY_xyz(v, r.x, r.y, r.z);
    float newZ = rotateZ_xyz(v, r.x, r.y);

    v = {newX, newY, newZ};
    v = v + transform.position;

    // storing logic
    transformedPoints[i] = v;
    projectedPoints[i]   = project(v, focal, screenWidth, screenHeight);
  }

  // read faces and rasterize
  for (size_t f = 0; f < mesh.faces.size(); f++)
  {
    const auto &face = mesh.faces[f];
    Vector3 A        = transformedPoints[face.v0];
    Vector3 B        = transformedPoints[face.v1];
    Vector3 C        = transformedPoints[face.v2];
    Vector3 N        = normalize(cross(A - B, C - B));

    // 0.1f is for ambient light, 0.9f scales the rest of it to 0.9
    float brightness = 0.1f + 0.9f * std::clamp(dot(N, light), 0.0f, 1.0f);

    auto pA = projectedPoints[face.v0];
    auto pB = projectedPoints[face.v1];
    auto pC = projectedPoints[face.v2];

    if (!pA || !pB || !pC)
      continue;

    if (edge(*pA, *pB, *pC) <= 0)
      continue;

    fillTriangle(map, *pA, *pB, *pC, decideChar(brightness));
  }
}
