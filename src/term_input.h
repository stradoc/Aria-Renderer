#pragma once
#include "raster.h"
#include <optional>

void enableRawMode();
void disableRawMode();
std::optional<char> readInput();
void pushFramebuffer(const Framebuffer &fb);
