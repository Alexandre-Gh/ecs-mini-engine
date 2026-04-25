/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "PhysicsPlugin.hpp"

extern "C" ECS::PhysicsSystem *createSystem()
{
    return new ECS::PhysicsSystem();
}

void ECS::PhysicsSystem::update(ECS::Registry &R, double dt)
{
    // Get all entities with Position, Velocity, and Hitbox components
    auto allEntities = R.getEntitiesWithComponent<ECS::Component::RigidBody>();
    for (auto entityIt = allEntities.begin(); entityIt != allEntities.end(); ++entityIt) {
        auto &entity = *entityIt;
        auto aPos = R.getComponent<ECS::Component::Position>(entity);
        auto aVel = R.getComponent<ECS::Component::Velocity>(entity);
        auto aHitbox = R.getComponent<ECS::Component::Hitbox>(entity);
        auto aRb = R.getComponent<ECS::Component::RigidBody>(entity);
        // Skip if the entity does not have Position, Velocity, or Hitbox
        if (!aPos || !aVel || !aHitbox) continue;
        // Apply the current position to the hitbox bounds
        ECS::Rect2Df aHitboxBounds = aHitbox->bounds;
        aHitboxBounds.x += aPos->vect.x;
        aHitboxBounds.y += aPos->vect.y;
        // Check for collisions with other entities
        for (auto otherEntityIt = std::next(entityIt); otherEntityIt != allEntities.end(); ++otherEntityIt) {
            auto &otherEntity = *otherEntityIt;
            auto bPos = R.getComponent<ECS::Component::Position>(otherEntity);
            auto bVel = R.getComponent<ECS::Component::Velocity>(otherEntity);
            auto bHitbox = R.getComponent<ECS::Component::Hitbox>(otherEntity);
            auto bRb = R.getComponent<ECS::Component::RigidBody>(otherEntity);
            // Skip if the other entity does not have Position, Velocity, or Hitbox
            if (!bPos || !bVel || !bHitbox) continue;
            // Apply the current position to the other entity's hitbox bounds
            ECS::Rect2Df bHitboxBounds = bHitbox->bounds;
            bHitboxBounds.x += bPos->vect.x;
            bHitboxBounds.y += bPos->vect.y;
            // Adjust velocities based on anticipated movement and overlap
            this->adjustVelocityForBounce(aPos, aVel, bPos, bVel, aHitboxBounds, bHitboxBounds, aRb, bRb, dt);
        }
    }
}

void ECS::PhysicsSystem::adjustVelocityForBounce(
    std::shared_ptr<ECS::Component::Position> aPos,
    std::shared_ptr<ECS::Component::Velocity> aVel,
    std::shared_ptr<ECS::Component::Position> bPos,
    std::shared_ptr<ECS::Component::Velocity> bVel,
    ECS::Rect2Df aFutureBounds,
    ECS::Rect2Df bFutureBounds,
    std::shared_ptr<ECS::Component::RigidBody> aRb,
    std::shared_ptr<ECS::Component::RigidBody> bRb,
    float dt)
{
    if (aRb->bounce == false && bRb->bounce == false) {
        return;
    }
    aFutureBounds.x += aVel->vect.x * dt;
    bFutureBounds.x += bVel->vect.x * dt;
    bool overlap = aFutureBounds.intersects(bFutureBounds);
    aFutureBounds.x -= aVel->vect.x * dt;
    bFutureBounds.x -= bVel->vect.x * dt;
    if (overlap) {
        if (bRb->bounce) {
            aVel->vect.x = 0;
        }
        if (aRb->bounce) {
            bVel->vect.x = 0;
        }
    }
    aFutureBounds.y += aVel->vect.y * dt;
    bFutureBounds.y += bVel->vect.y * dt;
    overlap = aFutureBounds.intersects(bFutureBounds);
    if (overlap) {
        if (bRb->bounce) {
            aVel->vect.y = 0;
        }
        if (aRb->bounce) {
            bVel->vect.y = 0;
        }
    }
}
