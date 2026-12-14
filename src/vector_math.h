#pragma once
#include <cmath>

struct Vector3
{
    float x;
    float y;
    float z;
};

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

inline Vector3 normalizeVector(Vector3 A)
{
  Vector3 result;
  float magnitude = std::sqrt(A.x * A.x + A.y * A.y + A.z * A.z);
  result.x        = A.x / magnitude;
  result.y        = A.y / magnitude;
  result.z        = A.z / magnitude;
  return result;
}
