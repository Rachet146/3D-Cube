#include "Timer.h"

Timer::Timer(double targetFPS, float maxDt)
{
    this -> maxDt = maxDt;
    if (targetFPS > 0)
    {
        targetFrameNS = (Uint64)(1'000'000'000.0 / targetFPS);
    }
    last = SDL_GetTicksNS();
    frameStart = SDL_GetTicksNS();
}
float Timer::Tick()
{   
    frameStart = SDL_GetTicksNS();
    dt = (frameStart - last) / 1'000'000'000.0f;
    last = frameStart;
    if (dt > maxDt)
    {
        dt = maxDt;
    }
    frames++;
    fpsTimer += dt;
    if (fpsTimer >= 0.25)
    {
        fps = frames / fpsTimer;
        frames = 0;
        fpsTimer = 0;
    }

    return dt;
}

void Timer::Wait()
{
    if (targetFrameNS == 0) return;
    Uint64 elapsed = SDL_GetTicksNS() - frameStart;
    if(elapsed < targetFrameNS)
    {
        SDL_DelayPrecise(targetFrameNS - elapsed);
    }

}
