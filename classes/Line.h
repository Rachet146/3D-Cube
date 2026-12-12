#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"
#include <cmath>

class Line
{
    public:
        Line(SDL_Renderer* renderer, SDL_Color color, Vector2 StartPoint, Vector2 EndPoint);
        void SetLine(Vector2 StartPoint, Vector2 EndPoint);
        void SetColor(SDL_Color color);
        float  GetLength() const 
        {
            Vector2 vector = EndPoint-StartPoint;
            return float (sqrt(pow(vector.x,2) + pow(vector.y,2)));
        }
        SDL_Color GetColor() const {return color;}
        Vector2 GetStart() const { return StartPoint; }
        Vector2 GetEnd() const   { return EndPoint; }
        void Draw() const;
    private:
        SDL_Renderer* renderer = nullptr;
        SDL_Color color;
        Vector2 StartPoint;
        Vector2 EndPoint;
};