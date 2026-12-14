// next step: z-buffer
// afterwards: camera
// afterwards: SDL3 refactor & cleanup

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <vector>

// project includes
#include "camera.h"
#include "framebuffer.h"
#include "mesh.h"
#include "raster.h"
#include "term_input.h"
#include "vector_math.h"

// global vars
constexpr int ver   = 120;
constexpr int hor   = 240;
constexpr int focal = 60;

// lighting and position
Vector3 sunDirection = normalize({1, 1, -1});
Transform transform  = {
    0,
    0,
    20,
};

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
    transform.rotation.x += 0.02f;
    transform.rotation.y += 0.02f;
    transform.rotation.z += 0.02f;

    clearGrid(map);
    renderMesh(*mesh, sunDirection, map, 100, transform, hor, ver);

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
