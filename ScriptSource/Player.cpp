/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "Player.hpp"

extern "C" ECS::PlayerScript *createScript()
{
    return new ECS::PlayerScript();
}

void ECS::PlayerScript::onStart()
{

}

void ECS::PlayerScript::onUpdate()
{
    
}

void ECS::PlayerScript::onCollision(ECS::entity_id id)
{
    auto e = Game->getComponent<ECS::Component::Tag>(id);
    if (e != nullptr) {
        if (e->value == "ennemy") {
            Game->destroyEntity(_selfID);
        }
    }
}
