#include "Rectangle.h"

Rectangle::Rectangle(SDL_Renderer* renderer, SDL_Color color, Vector2 position,Vector2 size): renderer(renderer), color(color)
{
    rect = { position.x, position.y, size.x, size.y };
}


void Rectangle::SetPosition(Vector2 position)
{
    rect.x = position.x;
    rect.y = position.y;
}
void Rectangle::SetSize(Vector2 size)
{
    rect.w = size.x;
    rect.h = size.y;
}
void Rectangle::SetColor(SDL_Color color)
{
    this->color = color;
}
void Rectangle::Draw() const
{
    if (!renderer)
    {
        return;
    }
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    if(isFilled)
    {
        SDL_RenderFillRect(renderer, &rect);
    }
    else
    {
        SDL_RenderRect(renderer, &rect);
    }
}