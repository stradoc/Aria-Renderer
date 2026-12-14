#pragma once
#include "camera.h"
#include "framebuffer.h"
#include "mesh.h"
#include "vector_math.h"

float edge(Vector2 A, Vector2 B, Vector2 P);
char decideChar(const Vector3 &position);
void fillTriangle(Grid &grid, Vector2 A, Vector2 B, Vector2 C, char ch);
void renderMesh(
    const Mesh &mesh, const Vector3 &light, Grid &map, float focal,
    Transform transform, int screenWidth, int screenHeight);
