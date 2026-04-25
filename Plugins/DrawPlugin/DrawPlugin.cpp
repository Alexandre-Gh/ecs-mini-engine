/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "DrawPlugin.hpp"
#include "Component/Position.hpp"
#include "Component/Drawable.hpp"

extern "C" ECS::DrawPlugin *createSystem()
{
    return new ECS::DrawPlugin();
}

void ECS::DrawPlugin::update(ECS::Registry &R, double dt)
{
    if (this->_window == nullptr) {
        return;
    }
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::Drawable>();
    for (auto &entity : allEntities) {
        auto pos = R.getComponent<ECS::Component::Position>(entity);
        auto drawable = R.getComponent<ECS::Component::Drawable>(entity);
        if (pos != nullptr) {
            if (drawable->center) {
                ECS::Vector2Df origin((float)drawable->sprite->getTextureRect().w / 2, (float)drawable->sprite->getTextureRect().h / 2);
                drawable->sprite->setOrigin(origin);
            }
            drawable->sprite->setPosition(pos->vect);
            _window->draw(*drawable->sprite);
        }
    }
}
