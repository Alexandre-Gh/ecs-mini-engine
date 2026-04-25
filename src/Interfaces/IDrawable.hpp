/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef ECS_I_DRAWABLE_H
    #define ECS_I_DRAWABLE_H

    #include "Types/Vector2D.hpp"
    #include "Types/Rect2D.hpp"
    #include <memory>

    namespace ECS {

        /**
        * The interface for Drawable assets used in the engine
        *
        * The abstraction has to use it's own methods to make the asset work.
        *
        */
        class IDrawable {
        public:
            virtual ~IDrawable() = default;

            /**
            * Method to clone the shared_ptr of the drawable
            * @return cloned drawable
            *
            */
            virtual std::shared_ptr<IDrawable> clone() const = 0;

            /**
            * Loads the drawable from a filepath
            * @param filepath filepath of the drawable
            *
            * @return was the drawable created properly.
            *
            */
            virtual bool loadFromFile(std::string filepath) = 0;

            /**
            * Set the position of the drawable
            * @param pos New position
            *
            */
            virtual void setPosition(const ECS::Vector2Df &pos) = 0;

            /**
            * Get the position of the drawable
            * @return Position of the drawable
            *
            */
            virtual const ECS::Vector2Df &getPosition() = 0;

            /**
            * Set the texture rect of the Drawable
            * @param rect New rect of the texture
            *
            */
            virtual void setTextureRect(const ECS::Rect2Di &rect) = 0;

            /**
            * Loads the audio from a filepath
            * @return Texture rect of the Drawable
            *
            */
            virtual const ECS::Rect2Di &getTextureRect() = 0;

            /**
            * Set the origin point of the drawable on the texture
            * @param pos Position on the texture.
            *
            */
            virtual void setOrigin(const ECS::Vector2Df &pos) = 0;

            /**
            * Get the origin point of the drawable on the texture
            * @return Origin point of the drawable on the texture
            *
            */
            virtual const ECS::Vector2Df &getOrigin() = 0;

            /**
            * Get the size of the texture of the drawable
            * @return Rect of the texture
            *
            */
            virtual const ECS::Vector2Du &getTextureSize() = 0;

            /**
            * Set the scale of the drawable
            * @param pos New scale
            *
            */
            virtual void setScale(const ECS::Vector2Df &scale) = 0;

            /**
            * Get the scale of the drawable
            * @return Scale of the drawable
            *
            */
            virtual const ECS::Vector2Df &getScale() = 0;
        };

    } // namespace ECS

#endif // ECS_IDRAWABLE_H
