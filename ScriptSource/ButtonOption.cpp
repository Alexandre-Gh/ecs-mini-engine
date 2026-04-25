/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ButtonOption.hpp"

extern "C" ECS::ButtonOption *createScript()
{
    return new ECS::ButtonOption();
}

void ECS::ButtonOption::onStart()
{
    this->_pos = Game->getComponent<ECS::Component::Position>(_selfID);
    this->_drawable = Game->getComponent<ECS::Component::Drawable>(_selfID);
    this->_hitbox = Game->getComponent<ECS::Component::Hitbox>(_selfID);

    ECS::Vector2Df cameraPos(800, 450);
    Game->getWindow()->getCamera()->setPosition(cameraPos);
}

void ECS::ButtonOption::onUpdate()
{
    ECS::Vector2Di mousePos = Game->getWindow()->getMousePosition();
    ECS::Rect2Df hboxReplaced = this->_hitbox->bounds;
    hboxReplaced.x += this->_pos->vect.x;
    hboxReplaced.y += this->_pos->vect.y;
    if (hboxReplaced.contains(mousePos.x, mousePos.y)) {
        this->_drawable->sprite = Game->getSprite("button_option_select");
    } else {
        this->_drawable->sprite = Game->getSprite("button_option");
    }
}

void ECS::ButtonOption::onClick()
{
    Game->loadWorld("options");
}
