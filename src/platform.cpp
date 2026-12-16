#include "platform.h"
#include "renderer.h"
#include <iostream>
#include <termios.h>
#include <unistd.h>

termios original;

void enableRawMode()
{
  tcgetattr(STDIN_FILENO, &original);
  // create a copy we'll use to edit so we can restore terminal settings at the
  // end
  termios rawMode = original;
  // set the flags, bitwise OR to pick the flags I want, then flip the bits and
  // AND to keep everything else unchanged
  rawMode.c_lflag &= ~(ICANON | ECHO | ISIG);
  rawMode.c_cc[VMIN]  = 0;
  rawMode.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &rawMode);
}

void disableRawMode()
{
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
  std::cout << "\x1b[?25h";
}

std::optional<char> readInput()
{
  char c;
  ssize_t n = read(STDIN_FILENO, &c, 1);
  if (n == 1)
  {
    return c;
  }
  return std::nullopt;
}

void pushFramebuffer(const Framebuffer &fb)
{
  // render the frame
  std::string frame = "\x1b[H";
  for (int y {}; y < fb.chars.height; y++)
  {
    for (int x {}; x < fb.chars.width; x++)
    {
      frame += fb.chars[x, y];
    }
    frame += '\n';
  }
  // output it
  std::cout << frame << std::flush;
}
