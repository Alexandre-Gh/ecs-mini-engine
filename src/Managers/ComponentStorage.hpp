/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef COMPONENTSTORAGE_HPP_
    #define COMPONENTSTORAGE_HPP_

    #include "../Entity.hpp"

    /**
    * ComponentStorage Interface
    *
    */
    class ComponentStorageBase {
        public:
            virtual ~ComponentStorageBase() = default;
            virtual void remove(ECS::entity_id id) = 0;
        };

    /**
    * Stores all of the components of a same type wrapped in a std::shared_ptr
    *
    * @tparam Component Struct of the component.
    */
    template <typename Component>
    class ComponentStorage : public ComponentStorageBase {
    public:
        std::vector<std::shared_ptr<Component>> storage;

        void resize(size_t entity_count) {
            if (entity_count >= storage.size()) {
                storage.resize(entity_count + 1);
            }
        }

        /**
        * Get component wrapped in a std::optional
        *
        * @param id Entity ID.
        */
        std::optional<std::shared_ptr<Component>> get(ECS::entity_id id) {
            if (id >= storage.size()) {
                return std::nullopt;
            }
            return storage[id];
        }

        /**
        * Add a component for an entity
        *
        * @param id Entity ID.
        */
        void add(ECS::entity_id id, std::shared_ptr<Component> component) {
            resize(id);
            storage[id] = std::move(component);
        }

        /**
        * Remove component from an entity
        *
        * @param id Entity ID.
        */
        void remove(ECS::entity_id id) {
            if (id < storage.size()) {
                storage[id] = nullptr;
            }
        }
    };

#endif
