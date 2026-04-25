/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "GravityPlugin.hpp"
#include "Component/RigidBody.hpp"
#include "Component/Velocity.hpp"

extern "C" ECS::GravitySystem *createSystem()
{
    return new ECS::GravitySystem();
}

void ECS::GravitySystem::update(ECS::Registry &R, double dt)
{
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::RigidBody>();
    for (auto &entity : allEntities) {
        auto rigidbody = R.getComponent<ECS::Component::RigidBody>(entity);
        auto vel = R.getComponent<ECS::Component::Velocity>(entity);
        if (vel != nullptr) {
            vel->vect.y += (this->_g * dt) * rigidbody->gravityScale;
        }
    }
}
