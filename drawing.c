#include <stdint.h>
#include "drawing.h"

typedef enum {
    CH_B = 0,
    CH_G = 8,
    CH_R = 16,
    CH_A = 24
} ColorChannel;

static inline void draw_gradient(uint16_t x, uint16_t y, int8_t stepValue, uint16_t stepWidth, uint16_t gradLength, uint8_t color, ColorChannel channel) {
    if (x >= WIDTH || y >= HEIGHT) {
        return;
    }
    uint32_t index = (uint32_t)y * WIDTH + x;
    uint8_t currentColor = color;
    for(uint16_t i = 0; i < gradLength; i+=stepWidth) {
        for(uint16_t j = 0; j < stepWidth; j++) {
            framebuffer[index] = (framebuffer[index] & ~(0xFFu << channel)) | ((uint32_t)currentColor << channel);
            index++;
        }
        currentColor += stepValue;
    }
}

void draw_pixels(void) {
    //access the file
    //check file format
    //read the file block by block
    //call draw_gradient on 4 channels in each block
    for(int i =0; i < HEIGHT; i++) {
        int x = HEIGHT/3;
        int y = x *2;
        if(i<x) {
            draw_gradient(0, i, 1, 3, WIDTH, 0x00, CH_R);
        }
        if(i>x && i <y) {
            draw_gradient(0, i, 1, 3, WIDTH, 0x00, CH_G);
        }
        if(i>y) {
            draw_gradient(0, i, 1, 3, WIDTH, 0x00, CH_B);
        }
        draw_gradient(0, i, 1, 2, WIDTH/2, 0x00, CH_A);
        draw_gradient(0, i, -1, 2, WIDTH/2, 0xFF, CH_A);
    }
}