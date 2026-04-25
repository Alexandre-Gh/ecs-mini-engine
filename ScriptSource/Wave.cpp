/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "Wave.hpp"
#include <random>

extern "C" ECS::WaveScript *createScript()
{
    return new ECS::WaveScript();
}

void ECS::WaveScript::onStart()
{
    pos = Game->getComponent<ECS::Component::Position>(_selfID);
    vel = Game->getComponent<ECS::Component::Velocity>(_selfID);
}

void ECS::WaveScript::onUpdate()
{
    if (pos->vect.x < 1200) {
        pos->vect.x = 1200;
    }
    if (cooldown < 0 && pos->vect.x < 1300)
    {
        int id = Game->createEntityFromPrefab("ennemy");
        Game->getComponent<ECS::Component::Position>(id)->vect.x = pos->vect.x - 30;
        Game->getComponent<ECS::Component::Position>(id)->vect.y = pos->vect.y + std::rand() % 400 - 400;
        cooldown = 0.5f;
    }
    cooldown -= Game->getDeltaTime();
}

void ECS::WaveScript::onCollision(ECS::entity_id id)
{
    
}
