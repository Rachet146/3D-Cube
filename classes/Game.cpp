#include "Game.h"

Game::Game(const std::string& title, int width, int height,
           const std::string& fontPath, int fontSize, double fps)
    : window(title, width, height), timer(fps)
{
    if (!window.IsValid()) return;
    font = TTF_OpenFont(fontPath.c_str(), fontSize);
    if (!font)
    {
        SDL_Log("Fuente: %s", SDL_GetError());
    }
}

Game::~Game()
{
    scenes.Change(nullptr);   //la escena actual muere con scenes
    if (font) TTF_CloseFont(font);
}

void Game::Run()
{
    bool running = true;
    while (running && !scenes.QuitRequested())
    {
        float dt = timer.Tick();

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT) running = false;
        }
        input.Update();

        scenes.Update(input, dt);

        window.Clear();
        scenes.Draw();
        window.Present();

        timer.Wait();
    }
}