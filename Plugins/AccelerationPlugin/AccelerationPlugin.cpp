/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "AccelerationPlugin.hpp"
#include "Component/Velocity.hpp"
#include "Component/Acceleration.hpp"

extern "C" ECS::AccelerationSystem *createSystem()
{
    return new ECS::AccelerationSystem();
}

void ECS::AccelerationSystem::update(ECS::Registry &R, double dt)
{
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::Acceleration>();
    for (auto &entity : allEntities) {
        auto acc = R.getComponent<ECS::Component::Acceleration>(entity);
        auto vel = R.getComponent<ECS::Component::Velocity>(entity);
        if (vel != nullptr) {
            vel->vect += acc->vect * dt;
        }
    }
}
