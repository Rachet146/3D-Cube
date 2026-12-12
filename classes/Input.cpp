#include "Input.h"


void Input::Update()
{
    previous = current;
    mousePrevious =  mouseCurrent;

    const bool* state =  SDL_GetKeyboardState(nullptr);

    for(int i = 0; i < SDL_SCANCODE_COUNT; i++)
    {
        current[i] = state[i];
    }
    float x, y;
    mouseCurrent = SDL_GetMouseState(&x, &y);
    mousePosition = Vector2(x, y);
}

bool Input::IsDown(SDL_Scancode key) const
{
    if (key < 0 ||key >= SDL_SCANCODE_COUNT)
    {
        return false ;
    }
    return current[key];
}

bool Input::WasPressed(SDL_Scancode key) const
{
    if (key < 0 ||key >= SDL_SCANCODE_COUNT)
    {
        return false ;
    }
    return (current[key] && !previous[key]);
}

bool Input::WasReleased(SDL_Scancode key) const
{
    if (key < 0 ||key >= SDL_SCANCODE_COUNT)
    {
        return false ;
    }
    return (!current[key] && previous[key]);
}

bool Input::IsMouseDown(int button) const
{
    return (mouseCurrent & SDL_BUTTON_MASK(button)) != 0;
}        


bool Input::WasMousePressed(int button) const
{
    SDL_MouseButtonFlags mask = SDL_BUTTON_MASK(button);
    return (mouseCurrent & mask) && !(mousePrevious & mask);
}