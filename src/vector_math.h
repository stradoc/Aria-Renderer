#pragma once
#include <cmath>
#include <vector>

struct Vector3
{
    float x;
    float y;
    float z;
};

inline Vector3 operator-(Vector3 a, Vector3 b)
{
  return {a.x - b.x, a.y - b.y, a.z - b.z};
}

inline Vector3 operator+(Vector3 a, Vector3 b)
{
  return {a.x + b.x, a.y + b.y, a.z + b.z};
}

inline Vector3 operator*(Vector3 a, float b)
{
  return {a.x * b, a.y * b, a.z * b};
}

inline Vector3 operator/(Vector3 a, float b)
{
  return {a.x / b, a.y / b, a.z / b};
}

struct Vector2
{
    float x;
    float y;
};

// read left to right A x B
inline Vector3 cross(Vector3 A, Vector3 B)
{
  Vector3 result;
  result.x = (A.y * B.z) - (B.y * A.z);
  result.y = -((A.x * B.z) - (B.x * A.z));
  result.z = (A.x * B.y) - (A.y * B.x);
  return result;
}

inline float dot(Vector3 A, Vector3 B)
{
  return (A.x * B.x + A.y * B.y + A.z * B.z);
}

inline Vector3 normalize(Vector3 A)
{
  Vector3 result;
  float magnitude = std::sqrt(A.x * A.x + A.y * A.y + A.z * A.z);
  result.x        = A.x / magnitude;
  result.y        = A.y / magnitude;
  result.z        = A.z / magnitude;
  return result;
}

// cross product
// A -> starting point for both vectors
// B -> first endpoint
// P -> second endpoint
inline float edge(Vector3 A, Vector3 B, Vector3 P)
{
  // ignore Zs
  Vector2 ab {(B.x - A.x), (B.y - A.y)};
  Vector2 ap {(P.x - A.x), (P.y - A.y)};
  return (ab.x * ap.y) - (ab.y * ap.x);
}
