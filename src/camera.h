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

struct Camera
{
    Vector3 position;
    float yaw;
    float pitch;
    float roll;
    float focal;
};

std::optional<Vector3>
project(Vector3 vertex, const Camera &camera, const Framebuffer &fb);

Vector3 rotateX(Vector3 vertex, float theta);

Vector3 rotateY(Vector3 vertex, float theta);

Vector3 modelToWorld(Vector3 vertex, const Transform &transform);

Vector3 worldToView(Vector3 vertex, const Camera &camera);

float rotateX_xyz(Vector3 point, float A, float B, float C);

float rotateY_xyz(Vector3 point, float A, float B, float C);

float rotateZ_xyz(Vector3 point, float A, float B);
