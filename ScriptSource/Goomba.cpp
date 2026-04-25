/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "Goomba.hpp"

extern "C" ECS::Goomba *createScript()
{
    return new ECS::Goomba();
}

void ECS::Goomba::onStart()
{
    this->_vel = Game->getComponent<ECS::Component::Velocity>(_selfID);
    if (Game->getGlobalVariable<bool>("easy_mode")) {
        this->_vel->vect.x /= 2;
    }
    this->_currentDirection = this->_vel->vect.x;
    this->_vel->vect.x = 0;
}

void ECS::Goomba::onUpdate()
{
    if (!this->_active) {
        return;
    }
    if (this->_isDead) {
        if (this->_deathCoolDown <= 0) {
            auto pos = Game->getComponent<ECS::Component::Position>(_selfID);
            if (!Game->getGlobalVariable<bool>("visual_sensitivity")) {
                this->spawnPrefabAt("explosion", pos->vect.x, pos->vect.y);
            }
            Game->destroyEntity(_selfID);
        }
        this->_deathCoolDown -= Game->getDeltaTime();
    } else {
        if (this->_vel->vect.x == 0) {
            this->_currentDirection = -this->_currentDirection;
            this->_vel->vect.x = this->_currentDirection;
        }
    }
}

void ECS::Goomba::onCollision(ECS::entity_id id)
{
    
}

void ECS::Goomba::onEnterCamera()
{
    this->_active = true;
    this->_vel->vect.x = this->_currentDirection;
}

void ECS::Goomba::onEvent(std::string event)
{
    if (event == "crushed") {
        this->_isDead = true;
        this->_vel->vect = {0, 0};
        Game->removeComponent<ECS::Component::Hitbox>(_selfID);
        Game->removeComponent<ECS::Component::RigidBody>(_selfID);
        Game->getComponent<ECS::Component::Drawable>(_selfID)->sprite = Game->getSprite("goomba_crushed");
    }
}
