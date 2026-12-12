#include "Triangle.h"


Triangle::Triangle(SDL_Renderer* renderer, SDL_Color color, Vector2 a, Vector2 b, Vector2 c):renderer(renderer),color(color), lines{ Line(renderer, color, Vector2(), Vector2()),
                     Line(renderer, color, Vector2(), Vector2()),
                     Line(renderer, color, Vector2(), Vector2()) }
{
    SetPoints(a, b, c);
}


void Triangle::SetPoints(Vector2 a, Vector2 b, Vector2 c)
{
    points[0] = a;
    points[1] = b;
    points[2] = c;
    lines[0].SetLine(points[0], points[1]);
    lines[1].SetLine(points[1], points[2]);
    lines[2].SetLine(points[2], points[0]);
}


void Triangle::SetColor(SDL_Color newColor)
{
    color = newColor;
    for (int i = 0; i < 3; i++)
    {
        lines[i].SetColor(newColor);   // que no se desincronicen
    }
}


void Triangle::Draw() const
{
    if (!renderer) return;
    if(IsFilled)
    {
        SDL_FColor c = { color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, color.a / 255.0f };
        SDL_Vertex v[3];
        for (int i = 0; i < 3; i++)
        {
            v[i].position = { points[i].x, points[i].y };
            v[i].color = c;
            v[i].tex_coord = { 0, 0 };
        }
        SDL_RenderGeometry(renderer, nullptr, v, 3, nullptr, 0);
    }
    else
    {
        for(int i = 0; i < 3; i++)
        {
            lines[i].Draw();
        }
    }
}