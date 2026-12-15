#pragma once
#include "camera.h"
#include "framebuffer.h"
#include "mesh.h"
#include "vector_math.h"

float edge(Vector3 A, Vector3 B, Vector3 P);
char decideChar(const Vector3 &position);
void fillTriangle(Framebuffer &fb, Vector3 A, Vector3 B, Vector3 C, char ch);
void renderMesh(
    const Mesh &mesh, const Vector3 &light, float focal, Framebuffer &fb,
    Transform transform);
