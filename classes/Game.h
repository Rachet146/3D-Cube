#pragma once
#include <memory>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "Window.h"
#include "Timer.h"
#include "Input.h"
#include "Scene.h"
#include "SceneManager.h"

class Game
{
public:
    Game(const std::string& title, int width, int height,
         const std::string& fontPath, int fontSize, double fps = 60.0);
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    bool IsValid() const { return window.IsValid() && font != nullptr; }

    Window& GetWindow() { return window; }
    TTF_Font* GetFont() const { return font; }
    SceneManager& GetScenes() { return scenes; }
    SDL_Renderer* GetRenderer() { return window.GetRenderer(); }

    void Run();  

private:
    // Orden de declaración = orden de creación. Se destruyen al revés. Para que no haya errores de destruir el window antes que el renderer
    Window window;
    TTF_Font* font = nullptr;
    Timer timer;
    Input input;
    SceneManager scenes;
};