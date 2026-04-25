/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Implementation
*/

#include "EntityManager.hpp"

ECS::EntityManager::EntityManager() : _livingEntityCount(0)
{
    for (entity_id id = 0; id < ECS_MAX_ENTITY; id++) {
        this->_availableIds[id] = ECS_MAX_ENTITY - 1 - id;
    }
}

const ECS::entity_id &ECS::EntityManager::createEntity()
{
    const entity_id &newID = this->_availableIds[this->_livingEntityCount];
    this->_aliveEntities[newID] = true;
    ++this->_livingEntityCount;
    return newID;
}

void ECS::EntityManager::destroyEntity(const entity_id &id)
{
    this->_aliveEntities[id] = false;
    this->_availableIds[--this->_livingEntityCount] = id;
}

std::vector<ECS::entity_id> ECS::EntityManager::getAllEntities()
{
    std::vector<entity_id> list;
    list.reserve(this->_livingEntityCount);

    for (entity_id i = 0; i < ECS_MAX_ENTITY; ++i) {
        if (this->_aliveEntities[i]) {
            list.push_back(i);
        }
    }
    return list;
}
