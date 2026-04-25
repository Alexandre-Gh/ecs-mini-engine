/*
** EPITECH PROJECT, 2025
** Rtype
** File description:
** SFMLDrawableText
*/

#include "SFMLDrawableText.hpp"

ECS::SFMLDrawableText::SFMLDrawableText() 
    : _pos{0, 0}, _origin{0, 0} // Initialize position and origin to zero
{
}

ECS::SFMLDrawableText::~SFMLDrawableText()
{
}

void ECS::SFMLDrawableText::setText(const std::string &text)
{
    this->_text.setString(text);
}

const std::string &ECS::SFMLDrawableText::getText() const
{
    return this->_text.getString();
}

void ECS::SFMLDrawableText::setPosition(const ECS::Vector2Df &pos)
{
    this->_text.setPosition(pos.x, pos.y);
    this->_pos = pos;
}

const ECS::Vector2Df &ECS::SFMLDrawableText::getPosition()
{
    return this->_pos;
}

bool ECS::SFMLDrawableText::setFont(const std::string &fontFilepath)
{
    if (!this->_font.loadFromFile(fontFilepath)) {
        return false;
    }
    this->_text.setFont(this->_font);
    return true;
}

void ECS::SFMLDrawableText::setCharacterSize(unsigned int size)
{
    this->_text.setCharacterSize(size);
}

const unsigned int ECS::SFMLDrawableText::getCharacterSize() const
{
    return this->_text.getCharacterSize();
}

void ECS::SFMLDrawableText::setOrigin(const ECS::Vector2Df &origin)
{
    this->_text.setOrigin(origin.x, origin.y);
    this->_origin = origin;
}

const ECS::Vector2Df &ECS::SFMLDrawableText::getOrigin()
{
    return this->_origin;
}

const sf::Text &ECS::SFMLDrawableText::getSFMLText()
{
    return this->_text;
}
