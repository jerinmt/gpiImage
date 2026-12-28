#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "drawing.h"

uint32_t framebuffer[WIDTH * HEIGHT];

int main(int argc, char* argv[]) {
    if(!SDL_Init(SDL_INIT_VIDEO)) { //check for errors
        fprintf(stderr, "SDL Init failed: %s \n", SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Event event;

    window = SDL_CreateWindow(
        "GPI Image Viewer", //Name at the top of the window
        WIDTH, //enlarging pixels
        HEIGHT,
        SDL_WINDOW_RESIZABLE //flags
    );
    if(window == NULL) {//check for errors and close sdl
        fprintf(stderr, "SDL Create window failed: %s \n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(
        window, //reference to parent window
        NULL  //type of render like vulkan, opengl
    );
    if(renderer == NULL) {//check for errors and close window and sdl
        fprintf(stderr, "SDL Create render failed: %s \n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    texture = SDL_CreateTexture(
        renderer, //reference to parent renderer
        SDL_PIXELFORMAT_ARGB8888,  //pixel formats
        SDL_TEXTUREACCESS_STREAMING,  //how much access to the texture should be given like fixed or changeable
        WIDTH,
        HEIGHT
    );
    if(texture == NULL) {//check for errors and close renderer, window and sdl
        fprintf(stderr, "SDL Create texture failed: %s \n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND); // honor per-pixel alpha
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST); //To help with scaling
    memset(framebuffer, 0xFF, sizeof(framebuffer));//initialising the framebuffer

    uint8_t is_running = 1;//running the loop continuously to show the window
    while(is_running) {
        while(SDL_PollEvent(&event)) { //Poll events like eventlisteners
            if(event.type == SDL_EVENT_QUIT) {
                is_running = 0;
            }
        }

        //Manipulate the pixels here
        draw_pixels();
        
        SDL_UpdateTexture(
            texture,
            NULL, //subsection of the area to render for partial rendering
            framebuffer, //data to be shown
            WIDTH * sizeof(uint32_t) //width of the texture in bytes
        );
        
        //Display the window
        SDL_RenderClear(renderer);
        SDL_RenderTexture(
            renderer,
            texture,
            NULL, //partial rendering source
            NULL  //partial rendering destination
        );
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);  //Destroy each from inside to outside
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit(); //opposite of SDL_Init()
    return EXIT_SUCCESS;
}
