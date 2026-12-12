// Scene.h
#pragma once
#include "Input.h"

class SceneManager;   

class Scene
{
public:
    virtual ~Scene() = default;                    
    virtual void Update(const Input& input, float dt) = 0;
    virtual void Draw() = 0;
};