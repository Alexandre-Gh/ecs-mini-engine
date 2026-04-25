/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef REGISTRY_HPP_
    #define REGISTRY_HPP_

    #include <memory>

    #include "EntityManager.hpp"
    #include "ComponentManager.hpp"

    namespace ECS
    {
        /**
        * Mediator that wraps Component and Entity manager, this should be where you
        * manipulate a world's content. It also contains all the entities of the world.
        *
        */
        class Registry {

            public:
                Registry()
                {
                    this->_entityManager = std::make_unique<ECS::EntityManager>();
                    this->_componentManager = std::make_unique<ECS::ComponentManager>();
                }

                ~Registry()
                {
                    std::vector<ECS::entity_id> allEntities = this->_entityManager->getAllEntities();
                    for (auto &e : allEntities) {
                        this->removeAllComponents(e);
                        this->destroyEntity(e);
                    }
                }

                const ECS::entity_id &createEntity()
                {
                    return this->_entityManager->createEntity();
                }

                void destroyEntity(const entity_id &id)
                {
                    this->_entityManager->destroyEntity(id);
                    this->removeAllComponents(id);
                }

                std::vector<ECS::entity_id> getAllEntities()
                {
                    return this->_entityManager->getAllEntities();
                }

                template <typename Component>
                void addComponent(ECS::entity_id id, Component comp)
                {
                    this->_componentManager->addComponent(id, comp);
                }

                template <typename Component>
                void removeComponent(ECS::entity_id id)
                {
                    this->_componentManager->removeComponent<Component>(id);
                }

                void removeAllComponents(ECS::entity_id id)
                {
                    this->_componentManager->removeAllComponents(id);
                }

                template <typename Component>
                std::shared_ptr<Component> getComponent(ECS::entity_id id)
                {
                    std::optional<std::shared_ptr<Component>> comp = this->_componentManager->getComponent<Component>(id);
                    if (comp == std::nullopt) {
                        return nullptr;
                    }
                    return comp.value();
                }

                template <typename Component>
                std::vector<ECS::entity_id> getEntitiesWithComponent()
                {
                    return this->_componentManager->getEntitiesWithComponent<Component>();
                }

                template <typename Component>
                ComponentStorage<Component> getComponents() {
                    // auto& storage = getComponentStorage<Component>();
                    return this->_componentManager->getComponentStorage<Component>();
                }


            private:
                std::unique_ptr<ECS::ComponentManager> _componentManager;
                std::unique_ptr<ECS::EntityManager> _entityManager;

        };
    }

#endif