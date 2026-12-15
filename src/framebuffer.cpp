#include "framebuffer.h"
#include <algorithm>
#include <iostream>
#include <limits>

Framebuffer makeFramebuffer(int width, int height)
{
  Framebuffer fb;
  fb.chars.width  = width;
  fb.chars.height = height;
  fb.depth.width  = width;
  fb.depth.height = height;
  fb.chars.cells.assign(width * height, ' ');
  fb.depth.cells.assign(width * height, std::numeric_limits<float>::infinity());
  return fb;
}

void clearFramebuffer(Framebuffer &fb)
{
  std::ranges::fill(fb.chars.cells, ' ');
  std::ranges::fill(fb.depth.cells, std::numeric_limits<float>::infinity());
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
