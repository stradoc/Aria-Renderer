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
#include "actions.h"
#include "camera.h"
#include "framebuffer.h"
#include "mesh.h"
#include "raster.h"
#include "term_input.h"
#include "vector_math.h"

// global vars
constexpr int screenWidth  = 240;
constexpr int screenHeight = 120;

// lighting and position
Vector3 sunDirection = normalize({1, 0, -1});

Transform transform = {
    .position {0, 0, 10},
    .rotation {0, 0, 0},
    .scale = 1,
};

Camera camera = {
    .position {0, 0, 0},
    .yaw   = 0,
    .pitch = 0,
    .roll  = 0,
    .focal = 100,
};

int main()
{
  Framebuffer map = makeFramebuffer(screenWidth, screenHeight);
  auto mesh       = loadObj("models/utah_teapot.obj");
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

    clearFramebuffer(map);
    renderMesh(*mesh, sunDirection, camera, map, transform);

    if (auto input = readInput())
    {
      if (input == 'q' || *input == 3)
      {
        running = false;
      }
      else
        handleMovementInput(*input, camera, 0.1f);
    }

    pushFramebuffer(map);
    // keep it at 60fps
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }
  return 0;
}
