#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

class Window
{
public:
    Window(const std::string& title, int width, int height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool IsValid() const { return valid; }
    SDL_Renderer* GetRenderer() const { return renderer; }
    int GetWidth() const { return width; }
    int GetHeight() const { return height; }

    void Clear(SDL_Color color = {0, 0, 0, 255});
    void Present();

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int width;
    int height;
    bool valid = false;
};