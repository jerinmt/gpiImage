#ifndef DRAWING_H
#define DRAWING_H

#include <stdint.h>

#define WIDTH 640
#define HEIGHT 360

extern uint32_t framebuffer[];
// Declare your function prototype
void draw_pixels(void);

#endif