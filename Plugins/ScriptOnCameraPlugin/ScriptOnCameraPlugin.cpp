/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ScriptOnCameraPlugin.hpp"
#include "Component/Script.hpp"
#include "Component/Hitbox.hpp"
#include "Component/Position.hpp"

extern "C" ECS::ScriptOnCameraSystem *createSystem()
{
    return new ECS::ScriptOnCameraSystem();
}

void ECS::ScriptOnCameraSystem::setWindow(std::shared_ptr<ECS::IWindow>& winPtr)
{
    if (winPtr != nullptr) {
        this->_camera = winPtr->getCamera();
    }
}

void ECS::ScriptOnCameraSystem::update(ECS::Registry &R, double dt)
{
    if (this->_camera == nullptr) {
        return;
    }
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::Script>();
    if (&R != _lastRegistry) {
        _entitiesInView.clear();
        _lastRegistry = &R;
    }
    for (auto &entity : allEntities) {
        auto pos = R.getComponent<ECS::Component::Position>(entity);
        auto hitbox = R.getComponent<ECS::Component::Hitbox>(entity);
        auto script = R.getComponent<ECS::Component::Script>(entity);
        if (!pos || !hitbox || !script) {
            continue;
        }
        auto hitboxBounds = hitbox->bounds;
        hitboxBounds.x += pos->vect.x;
        hitboxBounds.y += pos->vect.y;
        bool isInView = _camera->getBounds().intersects(hitboxBounds);
        auto it = _entitiesInView.find(entity);
        if (isInView) {
            if (it == _entitiesInView.end()) {
                _entitiesInView.insert(entity);
                script->content->onEnterCamera();
            }
        } else {
            if (it != _entitiesInView.end()) {
                _entitiesInView.erase(it);
                script->content->onExitCamera();
            }
        }
    }
}
