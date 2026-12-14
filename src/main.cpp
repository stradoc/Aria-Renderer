#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <vector>

// project includes
#include "framebuffer.h"
#include "mesh.h"
#include "raster.h"
#include "term_input.h"
#include "vector_math.h"

// global vars
constexpr int ver   = 60;
constexpr int hor   = 120;
constexpr int focal = 60;

// lighting
Vector3 sunDirection = normalizeVector({1, 1, -1});

// angles for rotation
float A {};
float B {};
float C {};

float rotateX_xyz(Vector3 point)
{
  return (
      point.x * cos(B) * cos(C) +
      point.y * (sin(A) * sin(B) * cos(C) + cos(A) * sin(C)) +
      point.z * (sin(A) * sin(C) - cos(A) * sin(B) * cos(C)));
}

float rotateY_xyz(Vector3 point)
{
  return (
      -point.x * cos(B) * sin(C) + // SIN(C) SHOULD BE SECOND
      point.y * (cos(A) * cos(C) - sin(A) * sin(B) * sin(C)) +
      point.z * (cos(A) * sin(B) * sin(C) + sin(A) * cos(C)));
}

float rotateZ_xyz(Vector3 point)
{
  return (
      point.x * sin(B) - point.y * sin(A) * cos(B) + point.z * cos(A) * cos(B));
}

int main()
{
  Grid map(ver, std::vector<char>(hor, ' '));
  auto mesh = loadObj("models/utah_teapot.obj");
  if (!mesh)
  {
    std::cerr << "couldn't load model\n";
    return 1;
  }

  bool running = true;
  enableRawMode();
  atexit(disableRawMode);

  // clear the screen and hide the cursor
  std::cout << "\x1b[2J\x1b[?25l";

  // game loop
  while (running)
  {
    clearGrid(map);
    renderMesh(*mesh, sunDirection, map, 100, 20, hor, ver);

    if (auto input = readInput())
    {
      if (input == 'q' || *input == 3)
      {
        running = false;
      }
    }

    pushFrameBuffer(map);
    // keep it at 60fps
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }
  return 0;
}
