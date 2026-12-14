#pragma once
#include "vector_math.h"
#include <optional>

std::optional<Vector2>
project(Vector3 vertex, float focal, int screenWidth, int screenHeight);
