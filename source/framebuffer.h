#pragma once
#include <stdint.h>

int fb_init(int width, int height, int depth);
void fb_putpixel(int x, int y, uint32_t color);
