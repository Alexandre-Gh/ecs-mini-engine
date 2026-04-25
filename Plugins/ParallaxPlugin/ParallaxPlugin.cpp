/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ParallaxPlugin.hpp"
#include "Component/Parallax.hpp"
#include "Component/Drawable.hpp"

extern "C" ECS::ParallaxSystem *createSystem()
{
    return new ECS::ParallaxSystem();
}

void ECS::ParallaxSystem::update(ECS::Registry &R, double dt)
{
    // Get all entities with a Parallax component
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::Parallax>();
    ECS::Rect2Di newRect;
    // Iterate over all entities with a Parallax component
    for (auto &entity : allEntities) {
        auto parallax = R.getComponent<ECS::Component::Parallax>(entity);
        auto drawable = R.getComponent<ECS::Component::Drawable>(entity);
        if (drawable != nullptr && parallax != nullptr) {
            newRect = drawable->sprite->getTextureRect();
            newRect.x += parallax->speed;
            if (newRect.x > newRect.w) {
                newRect.x = 0;
            }
            drawable->sprite->setTextureRect(newRect);
        }
    }
}
