#include "Line.h"



Line::Line(SDL_Renderer* renderer, SDL_Color color, Vector2 StartPoint, Vector2 EndPoint):renderer(renderer), color(color),StartPoint(StartPoint),EndPoint(EndPoint)
{

}


void Line::SetLine(Vector2 StartPoint, Vector2 EndPoint)
{
    this->StartPoint = StartPoint;
    this->EndPoint = EndPoint;
}

void Line::SetColor(SDL_Color color)
{
    this->color = color;
}

void Line::Draw() const
{
    if (!renderer)
    {
        return;
    }
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderLine(renderer, StartPoint.x, StartPoint.y, EndPoint.x, EndPoint.y);
}