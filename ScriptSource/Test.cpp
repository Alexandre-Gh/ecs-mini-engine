/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "Test.hpp"

extern "C" ECS::BulletScript *createScript()
{
    return new ECS::BulletScript();
}

void ECS::BulletScript::onStart()
{
    pos = Game->getComponent<ECS::Component::Position>(_selfID);
    vel = Game->getComponent<ECS::Component::Velocity>(_selfID);
    cooldown = 0;
}

void ECS::BulletScript::onUpdate()
{
    if (pos->vect.x > 1700) {
        Game->destroyEntity(_selfID);
    }
}

void ECS::BulletScript::onCollision(ECS::entity_id id)
{
    std::stringstream event;
    auto e = Game->getComponent<ECS::Component::Tag>(id);
    if (e != nullptr) {
        if (e->value.find("ennemy") != std::string::npos) {
            auto h = Game->getComponent<ECS::Component::Health>(id);
            if (h != nullptr) {
                h->health -= 1;
                if (h->health <= 0) {
                    auto enemy_pos = Game->getComponent<ECS::Component::Position>(id);
                    if (enemy_pos != nullptr) {
                        this->spawnPrefabAt("explosion_tm", enemy_pos->vect.x, enemy_pos->vect.y);
                        event << "ennemyDead " << enemy_pos->vect.x << " " << enemy_pos->vect.y;
                        Game->callEvent(event.str());
                        event.clear();
                    }
                    Game->destroyEntity(id);
                }
            }
            this->spawnPrefabAt("explosion", pos->vect.x, pos->vect.y);
            event << "bulletHit " << pos->vect.x << " " << pos->vect.y;
            Game->callEvent(event.str());
            event.clear();
            Game->destroyEntity(_selfID);
        }
    }
}
