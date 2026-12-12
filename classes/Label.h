#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include "Vector2.h"

class Label
{
public:
    Label(SDL_Renderer* renderer, TTF_Font* font, SDL_Color color, Vector2 position);
    ~Label();
    Label(const Label&) = delete;
    Label& operator=(const Label&) = delete;

    void SetText(const std::string& newText);
    void SetPosition(Vector2 position);
    void Draw() const;

private:
    SDL_Renderer* renderer = nullptr;
    TTF_Font* font = nullptr;     
    SDL_Texture* texture = nullptr;
    SDL_Color color;
    SDL_FRect rect = { 0, 0, 0, 0 };
    std::string text;
};