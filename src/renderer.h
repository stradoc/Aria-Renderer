#pragma once
#include "mesh.h"
#include "vector_math.h"
#include <optional>

struct Transform
{
    Vector3 position;
    Vector3 rotation;
    float scale;
};

struct Camera
{
    Vector3 position;
    float yaw;
    float pitch;
    float roll;
    float focal;
};

template <typename T> struct Grid2D
{
    int width;
    int height;
    std::vector<T> cells;

    T &operator[](int x, int y)
    {
      return cells[y * width + x];
    }

    const T &operator[](int x, int y) const
    {
      return cells[y * width + x];
    }
};

struct Framebuffer
{
    Grid2D<char> chars;
    Grid2D<float> depth;
};

// CAMERA
std::optional<Vector3>
project(Vector3 vertex, const Camera &camera, const Framebuffer &fb);

Vector3 rotateX(Vector3 vertex, float theta);

Vector3 rotateY(Vector3 vertex, float theta);

Vector3 modelToWorld(Vector3 vertex, const Transform &transform);

Vector3 worldToView(Vector3 vertex, const Camera &camera);

float rotateX_xyz(Vector3 point, float A, float B, float C);

float rotateY_xyz(Vector3 point, float A, float B, float C);

float rotateZ_xyz(Vector3 point, float A, float B);

// FRAMEBUFFER
Framebuffer makeFramebuffer(int width, int height);

void clearFramebuffer(Framebuffer &fb);

// RASTERIZER
float edge(Vector3 A, Vector3 B, Vector3 P);

char decideChar(const float brightness);

void fillTriangle(Framebuffer &fb, Vector3 A, Vector3 B, Vector3 C, char ch);

void renderMesh(
    const Mesh &mesh, const Vector3 &light, const Camera &camera,
    Framebuffer &fb, const Transform transform);
