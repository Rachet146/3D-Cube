#include "Engine.h"

struct MapTile
{
    Vector2 position;

    SDL_Color color;
};
class Map
{
    public:
    int layout[10][10] = {
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0 ,1},
        { 1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1},
        { 1, 0, 0, 0, 0, 0, 0, 0, 0 ,1},
        { 1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1}
    };
    std::vector<MapTile> tiles;

    Map()
    {
        for (int y = 0; y < 10; y++)
        {
            for (int x = 0; x < 10; x++)
            {
                if (layout[y][x] == 1)
                {
                    MapTile tile;
                    tile.position = Vector2(float(x * 32), float(y * 32));
                    tile.color = SDL_Color{ 255, 255, 255, 255 };
                    tiles.push_back(tile);
                }
            }
        }
    }

};