#pragma once
#include <SDL3/SDL.h>

class Timer
{
public:
    // targetFPS = 0 significa "sin límite" (por ejemplo si usas vsync)
    explicit Timer(double targetFPS = 60.0, float maxDt = 0.05f);

    float Tick();    // llamar al principio del frame; devuelve dt en segundos
    void Wait();     // llamar al final del frame; espera lo que falte

    float GetDt() const  { return dt; }
    float GetFPS() const { return fps; }

private:
    Uint64 last = 0;
    Uint64 frameStart = 0;
    Uint64 targetFrameNS = 0;
    float maxDt;
    float dt = 0.0f;

    // para calcular el FPS medio
    float fps = 0.0f;
    float fpsTimer = 0.0f;
    int frames = 0;
};