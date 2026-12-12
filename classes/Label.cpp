#include "Label.h"

Label::Label(SDL_Renderer* renderer, TTF_Font* font, SDL_Color color, Vector2 position): renderer(renderer), font(font), color(color)
{
    rect.x = position.x;
    rect.y = position.y;
}

Label::~Label()
{
    SDL_DestroyTexture(texture);   
}

void Label::SetText(const std::string& newText)
{
    if (newText == text) 
    {
        return; 
    }
    text = newText;

    SDL_DestroyTexture(texture);  
    texture = nullptr;
    rect.w = 0;
    rect.h = 0;

    if (text.empty()) 
    {
        return;
    }

    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), 0, color);
    if (!surface)
    {
        SDL_Log("Label: %s", SDL_GetError());
        return;
    }

    texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture)
    {
        SDL_Log("Label: %s", SDL_GetError());
    }
    else
    {
        rect.w = (float)surface->w;   
        rect.h = (float)surface->h;
    }

    SDL_DestroySurface(surface);
}

void Label::SetPosition(Vector2 position)
{
    rect.x = position.x;
    rect.y = position.y;
}

void Label::Draw() const
{
    if (texture)
    {
        SDL_RenderTexture(renderer, texture, nullptr, &rect);
    }
}