/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef COMPONENT_MANAGER_HPP_
    #define COMPONENT_MANAGER_HPP_

    #include <typeindex>
    #include <any>
    #include <iostream>
    #include <optional>
    #include <memory>
    #include <queue>
    #include <map>
    #include <unordered_map>
    #include <vector>
    #include <algorithm>

    #include "Entity.hpp"
    #include "ComponentStorage.hpp"

    namespace ECS
    {
        /**
        * Stores and Manages all of the components of all entities currently existing
        * The template "Component" corresponds to all of the structs avaliable in Components.hpp
        *
        */
        class ComponentManager {

            public:
                ComponentManager();

                /**
                * Add a component to an entity in the current world
                * @param id Entity ID
                * @tparam Component Component's struct which's values are setup or not
                *
                */
                template <typename Component>
                void addComponent(ECS::entity_id id, Component component) {
                    std::type_index index = typeid(Component);
                    if (this->_components.find(index) == this->_components.end()) {
                        this->registerComponentStorage<Component>();
                    }
                    auto& storage = getComponentStorage<Component>();
                    storage.add(id, std::move(std::make_shared<Component>(component)));
                    this->_entityWithComponent[index].push_back(id);
                    // std::cout << typeid(Component).name() << std::endl;
                }

                /**
                * Remove a component from an entity in the current world
                * @param id Entity ID
                * @tparam Component Component's struct
                *
                * @warning It should be called like this: removeComponent<ComponentStructType>(id)
                *
                */
                template <typename Component>
                void removeComponent(ECS::entity_id id) {
                    std::type_index index = typeid(Component);
                    auto& storage = getComponentStorage<Component>();
                    storage.remove(id);
                    this->_entityWithComponent[index].erase(std::remove(this->_entityWithComponent[index].begin(), this->_entityWithComponent[index].end(), id), this->_entityWithComponent[index].end());
                }

                /**
                * Remove all of the components from an entity
                * @param id Entity ID
                *
                */
                void removeAllComponents(ECS::entity_id id)
                {
                    for (auto &e : this->_components) {
                        this->_components[e.first]->remove(id);
                        this->_entityWithComponent[e.first].erase(std::remove(this->_entityWithComponent[e.first].begin(), this->_entityWithComponent[e.first].end(), id), this->_entityWithComponent[e.first].end());
                    }
                }

                /**
                * Get a component from an entity in the current world, you can then modify the shared_ptr component
                * to directly modify it's information inside the entity, no need to re-add it
                * @param id Entity ID
                * @tparam Component Component's struct
                * 
                * @warning It should be called like this: getComponent<ComponentStructType>(id)
                * 
                * @return Entity's component wrapped in a shared_ptr
                *
                */
                template <typename Component>
                std::optional<std::shared_ptr<Component>> getComponent(ECS::entity_id id) {
                    return getComponentStorage<Component>().get(id);
                }

                template <typename Component>
                std::shared_ptr<ComponentStorage<Component>> getComponents() {
                    return getComponentStorage<Component>();
                }

                /**
                * Returns a list of all the entities that have a component type, usefull when you create a System
                * or want to know only certain entities to increase performance
                * @tparam Component Component's struct
                * 
                * @warning It should be called like this: getEntitiesWithComponent<ComponentStructType>()
                *
                */
                template <typename Component>
                std::vector<ECS::entity_id> getEntitiesWithComponent()
                {
                    return _entityWithComponent[typeid(Component)];
                }

                /**
                * Returns the component storage of a component type
                * @tparam Component Component's struct
                * 
                * @warning It should be called like this: getComponentStorage<ComponentStructType>(id)
                * 
                * @return Entity's component Storage
                *
                */
                template <typename Component>
                ComponentStorage<Component>& getComponentStorage() {
                    if (_components.count(typeid(Component)) == 0) {
                        this->registerComponentStorage<Component>();
                    }
                    return *static_cast<ComponentStorage<Component>*>(_components[typeid(Component)].get());
                }

                template <typename Component>
                void registerComponentStorage() {
                    _components[typeid(Component)] = std::make_shared<ComponentStorage<Component>>();
                }

            private:
                std::unordered_map<std::type_index, std::vector<ECS::entity_id>> _entityWithComponent;
                std::unordered_map<std::type_index, std::shared_ptr<ComponentStorageBase>> _components;
        };
    }

#endif
