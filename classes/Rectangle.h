#pragma once
#include <SDL3/SDL.h>
#include "Vector2.h"


class Rectangle
{
    public:
        Rectangle(SDL_Renderer* renderer, SDL_Color color, Vector2 position, Vector2 size);
        Vector2 GetPosition() const { return Vector2(rect.x, rect.y); }
        Vector2 GetSize() const     { return Vector2(rect.w, rect.h); }
        SDL_Color GetColor() const  { return color; }
        const SDL_FRect& GetRect() const { return rect; }
        void SetFilled(bool value) { isFilled = value; }
        void SetPosition(Vector2 position);
        void SetSize(Vector2 size);
        void SetColor(SDL_Color Color);
        void Draw() const;
    private:
        SDL_Renderer* renderer = nullptr;
        SDL_Color color;
        SDL_FRect rect = { 0, 0, 0, 0 };
        bool isFilled = true;
};