/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "Ennemy.hpp"

extern "C" ECS::EnnemyScript *createScript()
{
    return new ECS::EnnemyScript();
}

void ECS::EnnemyScript::onStart()
{
    pos = Game->getComponent<ECS::Component::Position>(_selfID);
}

void ECS::EnnemyScript::onUpdate()
{
    // if (Game->getGlobalVariable<int>("dead") == 1) {
    //     Game->getComponent<ECS::Component::Velocity>(_selfID)->vect = ECS::Vector2Df{0, 0};
    // }
    if (pos->vect.x < -200) {
        Game->destroyEntity(_selfID);
    }
}

