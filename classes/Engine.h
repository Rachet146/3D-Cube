#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <memory>
#include <cmath>
#include <string>
#include <vector>
#include <iostream>
#include <random>
#include "Vector2.h"
#include "Label.h"
#include "Rectangle.h"
#include "Line.h"
#include "Triangle.h"
#include "Timer.h"
#include "Window.h"
#include "Input.h"
#include "Collision.h"
#include "Scene.h"
#include "SceneManager.h"
#include "Game.h"
#include "GameScene.h"



namespace Color
{
    constexpr SDL_Color White = {255, 255, 255, 255};
    constexpr SDL_Color Red   = {255, 0, 0, 255};
    constexpr SDL_Color Green = {0, 255, 0, 255};
    constexpr SDL_Color Gray  = {160, 160, 160, 255};
}