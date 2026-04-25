/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ScriptOnCollisionPlugin.hpp"
#include "Component/Position.hpp"
#include "Component/Hitbox.hpp"
#include "Component/Script.hpp"

extern "C" ECS::ScriptOnCollisionSystem *createSystem()
{
    return new ECS::ScriptOnCollisionSystem();
}

void ECS::ScriptOnCollisionSystem::update(ECS::Registry &R, double dt)
{
    auto allEntities = R.getEntitiesWithComponent<ECS::Component::Hitbox>();

    for (auto entityIt = allEntities.begin(); entityIt != allEntities.end(); ++entityIt) {
        auto &entity = *entityIt;
        auto aPos = R.getComponent<ECS::Component::Position>(entity);
        auto aHitbox = R.getComponent<ECS::Component::Hitbox>(entity);
        // Skip entity if it lacks Position or Hitbox
        if (!aPos || !aHitbox) continue;
        // Adjust hitbox bounds directly
        auto aHitboxBounds = aHitbox->bounds;
        aHitboxBounds.x += aPos->vect.x;
        aHitboxBounds.y += aPos->vect.y;
        // Check for collisions only with subsequent entities
        for (auto otherEntityIt = std::next(entityIt); otherEntityIt != allEntities.end(); ++otherEntityIt) {
            auto &otherEntity = *otherEntityIt;
            auto bPos = R.getComponent<ECS::Component::Position>(otherEntity);
            auto bHitbox = R.getComponent<ECS::Component::Hitbox>(otherEntity);
            // Skip if other entity lacks Position or Hitbox
            if (!bPos || !bHitbox) continue;
            // Adjust second entity's hitbox bounds
            auto bHitboxBounds = bHitbox->bounds;
            bHitboxBounds.x += bPos->vect.x;
            bHitboxBounds.y += bPos->vect.y;
            // Check if the hitboxes intersect and handle collisions
            if (aHitboxBounds.intersects(bHitboxBounds)) {
                // Inline script checks and calls onCollision()
                if (auto scriptOne = R.getComponent<ECS::Component::Script>(entity)) scriptOne->content->onCollision(otherEntity);
                if (auto scriptTwo = R.getComponent<ECS::Component::Script>(otherEntity)) scriptTwo->content->onCollision(entity);
            }
        }
    }
}
