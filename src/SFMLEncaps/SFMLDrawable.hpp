/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef ECS_SFML_DRAWABLE_HPP
    #define ECS_SFML_DRAWABLE_HPP

    #include "Interfaces/IDrawable.hpp"
    #include "GUI_SFML_Graphics.hpp"

    namespace ECS {

        // Interface for Drawable objects (e.g., sprites, text)
        class SFMLDrawable : public ECS::IDrawable {
        public:
            SFMLDrawable();
            ~SFMLDrawable();
            std::shared_ptr<IDrawable> clone() const override;

            bool loadFromFile(std::string filepath) override;
            void setPosition(const ECS::Vector2Df &pos) override;
            const ECS::Vector2Df &getPosition() override;
            void setTextureRect(const ECS::Rect2Di &rect) override;
            const ECS::Rect2Di &getTextureRect() override;
            void setOrigin(const ECS::Vector2Df &pos) override;
            const ECS::Vector2Df &getOrigin() override;
            const ECS::Vector2Du &getTextureSize();
            void setScale(const ECS::Vector2Df &scale) override;
            const ECS::Vector2Df &getScale() override;

            const sf::Sprite &getSFMLSprite();
        
        private:
            sf::Sprite _sprite;
            sf::Texture _texture;
            ECS::Vector2Df _pos;
            ECS::Vector2Du _textureSize;
            ECS::Vector2Df _origin;
            ECS::Vector2Df _scale;
            ECS::Rect2Di _rect;

        };

    } // namespace ECS

#endif // ECS_IDRAWABLE_H
