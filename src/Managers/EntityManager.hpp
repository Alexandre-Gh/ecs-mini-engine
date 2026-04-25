/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef ENTITY_MANAGER_HPP_
    #define ENTITY_MANAGER_HPP_
    
    #include <vector>
    #include <array>
    #include <bitset>
    #include "Entity.hpp"
    
    #define ECS_MAX_ENTITY 32000
    
    namespace ECS {
    
    class EntityManager {
    public:
        EntityManager();
    
        /**
        * Create an empty entity in the current world
        *
        * @return Created entity ID
        */
        const entity_id &createEntity();
    
        /**
        * Destroy an entity in the current world
        * @param id ID of the entity to destroy
        *
        */
        void destroyEntity(const entity_id &id);
    
        /**
        * Returns all of the entities in the registry
        *
        * @return List of all entities
        */
        std::vector<entity_id> getAllEntities();
    
    private:
        std::array<entity_id, ECS_MAX_ENTITY> _availableIds;  // Pool of entity IDs
        std::bitset<ECS_MAX_ENTITY> _aliveEntities;           // Tracks which entities are alive
        std::size_t _livingEntityCount;                       // Number of active entities
    };
    
    } // namespace ECS
    
#endif // ENTITY_MANAGER_HPP_