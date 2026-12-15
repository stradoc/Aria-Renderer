#pragma once
#include <string>
#include <vector>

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

void clearGrid(Framebuffer &fb);
void pushFrameBuffer(const Framebuffer &fb);
