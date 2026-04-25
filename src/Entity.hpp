/*
** EPITECH PROJECT, 2024
** RType
** File description:
** Entity Class
*/

#ifndef ENTITY_HPP_
    #define ENTITY_HPP_

    #include <memory>
    #include <optional>

    namespace ECS
    {
        using entity_id = std::size_t;

        /**
        * The definition of an entity, it is convertable to size_t
        *
        */
        class Entity {

            public:
                // Explicit constructor to prevent implicit construction from size_t
                explicit Entity(entity_id val) : _id(val) {}

                // Implicit conversion operator to size_t
                operator size_t() const { return _id; }

            protected:
                entity_id _id;
        };
    }

#endif