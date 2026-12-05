#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "helper.h"


void getMousePos(float x, float y)
{
    SDL_GetMouseState(&x,&y);
    printf("Window Position -> X: %0f, Y: %0f\n", x, y);
}

resources windowResources()
{
    SDL_Window *window = SDL_CreateWindow(
        "Physics simulator",                  // window title
        1280,                               // width, in pixels
        720,                               // height, in pixels
        SDL_WINDOW_OPENGL                  // flags - see below
    );

    if (window == NULL) {
        // In the case that the window could not be made...
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        return {nullptr,nullptr};
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    return {window, renderer};
}

void create_Menu(SDL_Renderer* renderer)
{
    SDL_FRect rect1;
    SDL_FRect visualizerWindow;     // Window where visuals will show
    SDL_FRect gravityButton;           
    SDL_FRect planetRotation;

    rect1 = {0,0,1280,720};
    visualizerWindow = {13,12,830,480};
    gravityButton = {860, 12, 180, 130};
    planetRotation = {1070, 12, 180, 130};

   
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 89,90,88, SDL_ALPHA_OPAQUE);
    SDL_RenderRect(renderer, &rect1);
    SDL_RenderFillRect(renderer, &rect1);
    SDL_SetRenderDrawColor(renderer, 0,0,0, SDL_ALPHA_OPAQUE);
    SDL_RenderRect(renderer, &visualizerWindow);
    SDL_RenderFillRect(renderer,&visualizerWindow);
    SDL_RenderRect(renderer, &gravityButton);
    SDL_RenderFillRect(renderer, &gravityButton);
    SDL_RenderRect(renderer, &planetRotation);
    SDL_RenderFillRect(renderer, &planetRotation);
}

TTF_TextEngine* createTextEngine(resources& res)
{
    if (!TTF_Init())
    {
        SDL_Log("SDL_ttf initialization failed: %s", SDL_GetError());
        return nullptr;
    }

    res.GPUDevice = SDL_CreateGPUDevice(
        SDL_GPU_SHADERFORMAT_SPIRV,
        true,
        nullptr
    );

    if (res.GPUDevice == nullptr)
    {
        SDL_Log("GPU device creation failed: %s", SDL_GetError());
        TTF_Quit();
        return nullptr;
    }

    TTF_TextEngine* textEngine = TTF_CreateGPUTextEngine(res.GPUDevice);

    if (textEngine == nullptr)
    {
        SDL_Log("Text engine creation failed: %s", SDL_GetError());
        SDL_DestroyGPUDevice(res.GPUDevice);
        res.GPUDevice = nullptr;
        TTF_Quit();
        return nullptr;
    }

    SDL_Log("GPU text engine created successfully");
    return textEngine;
}
