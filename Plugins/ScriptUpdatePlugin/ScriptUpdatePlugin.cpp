/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ScriptUpdatePlugin.hpp"
#include "Component/Script.hpp"

extern "C" ECS::ScriptUpdateSystem *createSystem()
{
    return new ECS::ScriptUpdateSystem();
}

void ECS::ScriptUpdateSystem::update(ECS::Registry &R, double dt)
{
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::Script>();
    for (auto &entity : allEntities) {
        auto s = R.getComponent<ECS::Component::Script>(entity);
        if (s != nullptr) {
            if (!s->hasStarted) {
                s->content->onStart();
                s->hasStarted = true;
            }
            s->content->onUpdate();
        }
    }
}
