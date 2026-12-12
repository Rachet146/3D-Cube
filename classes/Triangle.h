#pragma once
#include "Line.h"
#include <SDL3/SDL.h>
#include "Vector2.h"


class Triangle
{
public:
    Triangle(SDL_Renderer* renderer, SDL_Color color, Vector2 a, Vector2 b, Vector2 c);
    void SetPoints(Vector2 a, Vector2 b, Vector2 c);
    void SetColor(SDL_Color color);
    void Draw() const;
    void SetFill(bool value) { IsFilled = value; }
private:
    Line lines[3];
    Vector2 points[3];
    SDL_Renderer* renderer = nullptr;
    SDL_Color color = { 255, 255, 255, 255 };
    bool IsFilled = false;
};