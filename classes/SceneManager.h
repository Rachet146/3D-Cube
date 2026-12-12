// SceneManager.h
#pragma once
#include "Scene.h"
#include <memory>
#include <utility>
class SceneManager
{
public:
    void Change(std::unique_ptr<Scene> next) { pending = std::move(next); }
    void Update(const Input& input, float dt);
    void Draw();
    bool HasScene() const { return current != nullptr; }
    void Quit() { quitRequested = true; }
    bool QuitRequested() const { return quitRequested; }
    

private:
    std::unique_ptr<Scene> current;
    std::unique_ptr<Scene> pending;   
    bool quitRequested = false;
};