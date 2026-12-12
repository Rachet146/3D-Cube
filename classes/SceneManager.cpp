#include "SceneManager.h"


void SceneManager::Update(const Input& input, float dt)
{
    if (pending)
    {
        current = std::move(pending);
    }
    if (current)
    {
        current->Update(input, dt);
    }
}

void SceneManager::Draw()
{
    if (current)
    {
        current->Draw();
    }
}