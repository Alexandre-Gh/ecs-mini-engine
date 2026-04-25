/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "Checkbox.hpp"

extern "C" ECS::Checkbox *createScript()
{
    return new ECS::Checkbox();
}

void ECS::Checkbox::onStart()
{
    this->_tag = Game->getComponent<ECS::Component::Tag>(_selfID);
    this->_drawable = Game->getComponent<ECS::Component::Drawable>(_selfID);
    if (this->_tag) {
        this->_currentValue = Game->getGlobalVariable<bool>(this->_tag->value);
        this->setSpriteFromValue();
    }
}

void ECS::Checkbox::onUpdate()
{

}

void ECS::Checkbox::onClick()
{
    if (this->_tag) {
        this->_currentValue = !this->_currentValue;
        Game->setGlobalVariable(this->_tag->value, this->_currentValue);
        this->setSpriteFromValue();
    }
}

void ECS::Checkbox::setSpriteFromValue()
{
    std::string spriteName = "checkbox";
    spriteName += this->_currentValue ? "_on" : "_off";
    this->_drawable->sprite = Game->getSprite(spriteName);
}
