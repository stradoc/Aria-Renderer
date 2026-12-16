#include "actions.h"
#include "camera.h"
#include <cctype>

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
