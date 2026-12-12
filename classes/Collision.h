#pragma once
#include "Vector2.h"
#include <SDL3/SDL.h>
struct Hit
{
    bool collided = false;
    Vector2 normal;
    float depth = 0.0f;
};
namespace Collision
{
    bool PointRect(Vector2 point, const SDL_FRect& rect);
    bool RectRect(const SDL_FRect& a, const SDL_FRect& b);
    bool CircleCircle(Vector2 c1, float r1, Vector2 c2, float r2);
    bool CircleRect(Vector2 center, float radius, const SDL_FRect& rect);
    Hit  RectRectHit(const SDL_FRect& a, const SDL_FRect& b);
}