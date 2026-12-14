#pragma once
#include <string>
#include <vector>

using Frame = std::string;
using Grid  = std::vector<std::vector<char>>;

void clearGrid(Grid &grid);
void setCell(Grid &grid, int x, int y, char ch);
void pushFrameBuffer(const Grid &grid);
