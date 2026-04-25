/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "AutoGoto.hpp"

extern "C" ECS::AutoGoto *createScript()
{
    return new ECS::AutoGoto();
}

void ECS::AutoGoto::onStart()
{
    this->_tag = Game->getComponent<ECS::Component::Tag>(_selfID);
}

void ECS::AutoGoto::onUpdate()
{
    this->_cooldown -= Game->getDeltaTime();
    if (this->_cooldown < 0) {
        Game->loadWorld(this->_tag->value);
    }
}
