#pragma once

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

struct resources
{
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_GPUDevice* GPUDevice;
};

resources windowResources();
void create_Menu(SDL_Renderer* renderer);
void getMousePos(float x, float y);
void createText();
resources createTextEngine();