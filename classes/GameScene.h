#pragma once
#include <memory>
#include "Scene.h"
#include "Game.h"

class GameScene : public Scene
{
protected:
    explicit GameScene(Game& g) : game(g) {}

    // Atajos 
    SDL_Renderer* Renderer() const { return game.GetWindow().GetRenderer(); }
    TTF_Font* Font() const { return game.GetFont(); }
    void Quit() { game.GetScenes().Quit(); }

    // Cambio de escena: ChangeTo<"Nombre_Escena">();
    template <typename T>
    void ChangeTo()
    {
        game.GetScenes().Change(std::make_unique<T>(game));
    }

    Game& game;
};