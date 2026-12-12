#include "Collision.h"
#include <algorithm>
#include <cmath>

namespace Collision
{
    bool PointRect(Vector2 p, const SDL_FRect& r)
    {
        return p.x >= r.x && p.x <= r.x + r.w &&
               p.y >= r.y && p.y <= r.y + r.h;
    }

    bool RectRect(const SDL_FRect& a, const SDL_FRect& b)
    {
        return a.x < b.x + b.w && a.x + a.w > b.x &&
               a.y < b.y + b.h && a.y + a.h > b.y;
    }

    Hit RectRectHit(const SDL_FRect& a, const SDL_FRect& b)
    {
        Hit hit;
        float overlapX = std::min(a.x + a.w, b.x + b.w) - std::max(a.x, b.x);
        float overlapY = std::min(a.y + a.h, b.y + b.h) - std::max(a.y, b.y);
        if (overlapX <= 0 || overlapY <= 0) return hit;   // no se tocan

        hit.collided = true;
        float ax = a.x + a.w / 2, ay = a.y + a.h / 2;
        float bx = b.x + b.w / 2, by = b.y + b.h / 2;

        if (overlapX < overlapY)
        {
            hit.depth = overlapX;
            hit.normal = Vector2(ax < bx ? -1.0f : 1.0f, 0.0f);
        }
        else
        {
            hit.depth = overlapY;
            hit.normal = Vector2(0.0f, ay < by ? -1.0f : 1.0f);
        }
        return hit;
    }
}