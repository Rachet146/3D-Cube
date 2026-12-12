#include "Window.h"

Window::Window(const std::string& title, int width, int height)
    : width(width), height(height)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL_Init: %s", SDL_GetError());
        return;
    }
    if (!TTF_Init())
    {
        SDL_Log("TTF_Init: %s", SDL_GetError());
        return;
    }
    window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if (!window)
    {
        SDL_Log("SDL_CreateWindow: %s", SDL_GetError());
        return;
    }
    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer)
    {
        SDL_Log("SDL_CreateRenderer: %s", SDL_GetError());
        return;
    }
    valid = true;
}

Window::~Window()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}
void Window::Clear(SDL_Color color)
{
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderClear(renderer);
}
void Window::Present()
{
    SDL_RenderPresent(renderer);
}

