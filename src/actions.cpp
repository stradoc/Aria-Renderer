#include "actions.h"
#include <cctype>

void handleMovementInput(char c, Vector3 &position, float increment)
{
  switch (std::toupper(static_cast<unsigned char>(c)))
  {
  case 'W':
    // move forward
    position.z -= increment;
    break;
  case 'A':
    // move left
    position.x += increment;
    break;
  case 'S':
    // move backward
    position.z += increment;
    break;
  case 'D':
    // move right
    position.x -= increment;
    break;
  case 'C':
    // move down
    position.y -= increment;
    break;
  case ' ':
    // move up
    position.y += increment;
    break;
  }
}
