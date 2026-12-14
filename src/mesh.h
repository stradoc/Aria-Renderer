#pragma once

#include "vector_math.h"
#include <optional>
#include <string>
#include <vector>

struct Face
{
    int v0;
    int v1;
    int v2;
};

struct Mesh
{
    std::vector<Vector3> verticies;
    std::vector<Face> faces;
};

std::optional<Mesh> loadObj(const std::string &path);
