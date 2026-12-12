#pragma once
#include <SDL3/SDL.h>
#include <array>
#include "Vector2.h"

class Input
{
public:
    Input() = default;

    void Update(); 

    bool IsDown(SDL_Scancode key) const;
    bool WasPressed(SDL_Scancode key) const;
    bool WasReleased(SDL_Scancode key) const;

    Vector2 GetMousePosition() const { return mousePosition; }
    bool IsMouseDown(int button) const;        
    bool WasMousePressed(int button) const;

private:
    std::array<bool, SDL_SCANCODE_COUNT> current{};
    std::array<bool, SDL_SCANCODE_COUNT> previous{};

    SDL_MouseButtonFlags mouseCurrent = 0;
    SDL_MouseButtonFlags mousePrevious = 0;
    Vector2 mousePosition;
};