#pragma once
#include "framebuffer.h"
#include "vector_math.h"
#include <optional>

struct Transform
{
    Vector3 position;
    Vector3 rotation;
    float scale;
};

std::optional<Vector3> project(Vector3 vertex, float focal, Framebuffer &fb);
float rotateX_xyz(Vector3 point, float A, float B, float C);
float rotateY_xyz(Vector3 point, float A, float B, float C);
float rotateZ_xyz(Vector3 point, float A, float B);
