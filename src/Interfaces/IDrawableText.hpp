/*
** EPITECH PROJECT, 2025
** Rtype
** File description:
** IDrawableText
*/

#ifndef ECS_I_DRAWABLE_TEXT_H
    #define ECS_I_DRAWABLE_TEXT_H

    #include <memory>
    #include "Types/Vector2D.hpp"

    namespace ECS {

        /**
        * The interface for Drawable text assets used in the engine
        *
        * The abstraction has to use its own methods to make the text work.
        *
        */
        class IDrawableText {
        public:
            virtual ~IDrawableText() = default;

            /**
            * Set the string of the drawable text
            * @param text New text string
            *
            */
            virtual void setText(const std::string &text) = 0;

            /**
            * Get the string of the drawable text
            * @return Text string of the drawable
            *
            */
            virtual const std::string &getText() const = 0;

            /**
            * Set the position of the drawable text
            * @param pos New position
            *
            */
            virtual void setPosition(const ECS::Vector2Df &pos) = 0;

            /**
            * Get the position of the drawable text
            * @return Position of the drawable
            *
            */
            virtual const ECS::Vector2Df &getPosition() = 0;

            /**
            * Set the font of the drawable text
            * @param font New font to use
            *
            */
            virtual bool setFont(const std::string &fontFilepath) = 0;

            /**
            * Set the character size of the drawable text
            * @param size New character size
            *
            */
            virtual void setCharacterSize(unsigned int size) = 0;

            /**
            * Get the character size of the drawable text
            * @return Character size of the drawable
            *
            */
            virtual const unsigned int getCharacterSize() const = 0;

            /**
            * Set the origin point of the drawable text
            * @param origin Origin position on the text
            *
            */
            virtual void setOrigin(const ECS::Vector2Df &origin) = 0;

            /**
            * Get the origin point of the drawable text
            * @return Origin point of the drawable text
            *
            */
            virtual const ECS::Vector2Df &getOrigin() = 0;

        };

    } // namespace ECS

#endif // ECS_I_DRAWABLE_TEXT_H
