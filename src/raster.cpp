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
    projectedPoints[i]   = project(v, camera, fb);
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
    float brightness = 0.1f + 0.9f * std::clamp(dot(N, light), 0.0f, 1.0f);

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
