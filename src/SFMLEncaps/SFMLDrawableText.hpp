/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef ECS_SFML_DRAWABLE_TEXT_HPP
    #define ECS_SFML_DRAWABLE_TEXT_HPP

    #include "Interfaces/IDrawableText.hpp"
    #include "GUI_SFML_Graphics.hpp"

    namespace ECS {

        // Interface for Drawable objects (e.g., sprites, text)
        class SFMLDrawableText : public ECS::IDrawableText {
        public:
            SFMLDrawableText();
            ~SFMLDrawableText();

            void setText(const std::string &text);
            const std::string &getText() const;
            void setPosition(const ECS::Vector2Df &pos);
            const ECS::Vector2Df &getPosition();
            bool setFont(const std::string &fontFilapath);
            void setCharacterSize(unsigned int size);
            const unsigned int getCharacterSize() const;
            void setOrigin(const ECS::Vector2Df &origin);
            const ECS::Vector2Df &getOrigin();

            const sf::Text &getSFMLText();
        
        private:
            sf::Font _font;
            sf::Text _text;
            ECS::Vector2Df _pos;
            ECS::Vector2Df _origin;

        };

    } // namespace ECS

#endif // ECS_IDRAWABLE_H
