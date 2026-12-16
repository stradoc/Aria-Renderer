#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

// project includes
#include "mesh.h"
#include "platform.h"
#include "renderer.h"
#include "vector_math.h"

// global vars
constexpr int screenWidth  = 240;
constexpr int screenHeight = 120;

// game logic
#pragma region
void handleMovementInput(char c, Camera &cam, float speed)
{
  Vector3 forward = rotateY({0, 0, 1}, cam.yaw);
  Vector3 right   = rotateY({1, 0, 0}, cam.yaw);
  switch (std::toupper(static_cast<unsigned char>(c)))
  {
  // forward/backward
  case 'W':
    cam.position = cam.position + forward * speed;
    break;
  case 'S':
    cam.position = cam.position - forward * speed;
    break;

  // right/left
  case 'D':
    cam.position = cam.position + right * speed;
    break;
  case 'A':
    cam.position = cam.position - right * speed;
    break;

  // up/down
  case 'C':
    // move down
    cam.position.y -= speed;
    break;
  case ' ':
    // move up
    cam.position.y += speed;
    break;

  // rotations
  // up/down
  case 'I':
    cam.pitch -= speed / 10;
    break;
  case 'K':
    cam.pitch += speed / 10;
    break;

  // right/left
  case 'L':
    cam.yaw += speed / 10;
    break;
  case 'J':
    cam.yaw -= speed / 10;
    break;

  // roll
  case 'U':
    cam.roll += speed / 10;
    break;
  case 'O':
    cam.roll -= speed / 10;
    break;
  }
}
#pragma endregion

// Objects and Lighting
#pragma region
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
#pragma endregion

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
