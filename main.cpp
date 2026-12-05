#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>
#include "helper.h"
#include <SDL3_ttf/SDL_ttf.h>

float x;
float y;
bool done {false}; 
 

int main(int argc, char* argv[]) {
    
    resources window = windowResources();
    //createTextEngine();
    SDL_Init(SDL_INIT_VIDEO);         
    create_Menu(window.renderer);

    SDL_RenderPresent(window.renderer);

    while (!done) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
            getMousePos(0,0);
        }
    }

    // Close and destroy the window
    SDL_DestroyWindow(window.window);

    // Clean up
    SDL_Quit();
    return 0;
}