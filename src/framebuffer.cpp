#include "framebuffer.h"
#include <algorithm>
#include <iostream>

void clearGrid(Grid &grid)
{
  for (auto &row : grid)
  {
    std::ranges::fill(row, ' ');
  }
}

void setCell(Grid &grid, int x, int y, char ch)
{
  grid[y][x] = ch;
}

void pushFrameBuffer(const Grid &grid)
{
  // render the frame
  Frame frameBuffer = "\x1b[H";
  for (const auto &row : grid)
  {
    for (const auto cell : row)
    {
      frameBuffer += cell;
    }
    frameBuffer += '\n';
  }

  // output it
  std::cout << frameBuffer << std::flush;
}
