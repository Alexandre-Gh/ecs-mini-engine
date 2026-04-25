/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "Slider.hpp"

extern "C" ECS::Slider *createScript()
{
    return new ECS::Slider();
}

void ECS::Slider::onStart()
{
    this->_pos = Game->getComponent<ECS::Component::Position>(_selfID);
    this->_tag = Game->getComponent<ECS::Component::Tag>(_selfID);

    this->_initialPosition = this->_pos->vect;
    this->_currentPosition = this->_initialPosition;

    if (this->_tag) {
        this->_value = Game->getGlobalVariable<unsigned int>(this->_tag->value);
    }
    this->_pos->vect = this->_currentPosition;
    this->_pos->vect.x += this->_value;
}

void ECS::Slider::onUpdate()
{
    if (!this->_interacting) {
        return;
    }
    if (!Game->getWindow()->isLeftMousePressed()) {
        this->_interacting = false;
        return;
    }
    ECS::Vector2Di mousePos = Game->getWindow()->getMousePosition();
    this->_currentPosition.x = std::clamp((float)mousePos.x, this->_initialPosition.x, this->_initialPosition.x + 100);
    this->_currentPosition.y = this->_initialPosition.y;

    this->_value = this->_currentPosition.x - this->_initialPosition.x;
    this->_pos->vect = this->_currentPosition;
    if (this->_tag) {
        Game->setGlobalVariable(this->_tag->value, _value);
    }
}

void ECS::Slider::onClick()
{
    this->_interacting = true;
}
