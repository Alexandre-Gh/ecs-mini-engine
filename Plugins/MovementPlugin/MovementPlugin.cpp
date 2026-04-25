/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "MovementPlugin.hpp"
#include "Component/Position.hpp"
#include "Component/Velocity.hpp"

extern "C" ECS::MovementSystem *createSystem()
{
    return new ECS::MovementSystem();
}

void ECS::MovementSystem::update(ECS::Registry &R, double dt)
{
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::Velocity>();
    for (auto &entity : allEntities) {
        auto pos = R.getComponent<ECS::Component::Position>(entity);
        auto vel = R.getComponent<ECS::Component::Velocity>(entity);
        if (vel != nullptr) {
            pos->vect += vel->vect * dt;
        }
    }
}
