/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ScriptOnClickPlugin.hpp"
#include "Component/Script.hpp"
#include "Component/Hitbox.hpp"
#include "Component/Position.hpp"

extern "C" ECS::ScriptOnClickSystem *createSystem()
{
    return new ECS::ScriptOnClickSystem();
}

void ECS::ScriptOnClickSystem::update(ECS::Registry &R, double dt)
{
    if (this->_window == nullptr) {
        return;
    }
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::Script>();
    this->_mousePos = this->_window->getMousePosition();
    for (auto &entity : allEntities) {
        auto p = R.getComponent<ECS::Component::Position>(entity);
        auto s = R.getComponent<ECS::Component::Script>(entity);
        auto h = R.getComponent<ECS::Component::Hitbox>(entity);
        if (s != nullptr && h != nullptr && p != nullptr) {
            auto hitboxBounds = h->bounds;
            hitboxBounds.x += p->vect.x;
            hitboxBounds.y += p->vect.y;
            if (hitboxBounds.contains(this->_mousePos.x, this->_mousePos.y)
                && this->_window->isLeftMouseJustPressed()) {
                s->content->onClick();
            }
        }
    }
}
