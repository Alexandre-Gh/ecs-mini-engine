/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#include "SFMLDrawable.hpp"

ECS::SFMLDrawable::SFMLDrawable()
{

}

ECS::SFMLDrawable::~SFMLDrawable()
{

}

std::shared_ptr<ECS::IDrawable> ECS::SFMLDrawable::clone() const
{
    auto clone = std::make_shared<ECS::SFMLDrawable>(*this);
    return clone;
}

bool ECS::SFMLDrawable::loadFromFile(std::string filepath)
{
    if (!this->_texture.loadFromFile(filepath)) {
        return false;
    }
    this->_texture.setRepeated(true);
    this->_sprite.setTexture(this->_texture, true);
    this->_textureSize.x = this->_texture.getSize().x;
    this->_textureSize.y = this->_texture.getSize().y;
    sf::IntRect rect = this->_sprite.getTextureRect();
    this->_rect = ECS::Rect2Di{rect.left, rect.top, rect.width, rect.height};
    return true;
}

void ECS::SFMLDrawable::setPosition(const ECS::Vector2Df &pos)
{
    this->_sprite.setPosition(pos.x, pos.y);
    this->_pos.x = pos.x;
    this->_pos.y = pos.y;
}

const ECS::Vector2Df &ECS::SFMLDrawable::getPosition()
{
    return this->_pos;
}

void ECS::SFMLDrawable::setTextureRect(const ECS::Rect2Di &rect)
{
    this->_rect = rect;
    sf::IntRect intRect(rect.x, rect.y, rect.w, rect.h);
    this->_sprite.setTextureRect(intRect);
}

const ECS::Rect2Di &ECS::SFMLDrawable::getTextureRect()
{
    return this->_rect;
}

void ECS::SFMLDrawable::setOrigin(const ECS::Vector2Df &pos)
{
    this->_sprite.setOrigin(pos.x, pos.y);
    this->_origin.x = pos.x;
    this->_origin.y = pos.y;
}

const ECS::Vector2Df &ECS::SFMLDrawable::getOrigin()
{
    return this->_origin;
}

const ECS::Vector2Du &ECS::SFMLDrawable::getTextureSize()
{
    return this->_textureSize;
}

const sf::Sprite &ECS::SFMLDrawable::getSFMLSprite()
{
    return this->_sprite;
}

void ECS::SFMLDrawable::setScale(const ECS::Vector2Df &scale)
{
    this->_sprite.setScale(scale.x, scale.y);
    this->_scale.x = scale.x;
    this->_scale.y = scale.y;
}

const ECS::Vector2Df &ECS::SFMLDrawable::getScale()
{
    return this->_scale;
}
