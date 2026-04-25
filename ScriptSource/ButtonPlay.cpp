/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ButtonPlay.hpp"

extern "C" ECS::ButtonPlay *createScript()
{
    return new ECS::ButtonPlay();
}

void ECS::ButtonPlay::onStart()
{
    this->_pos = Game->getComponent<ECS::Component::Position>(_selfID);
    this->_drawable = Game->getComponent<ECS::Component::Drawable>(_selfID);
    this->_hitbox = Game->getComponent<ECS::Component::Hitbox>(_selfID);

    ECS::Vector2Df cameraPos(800, 450);
    Game->getWindow()->getCamera()->setPosition(cameraPos);
}

void ECS::ButtonPlay::onUpdate()
{
    ECS::Vector2Di mousePos = Game->getWindow()->getMousePosition();
    ECS::Rect2Df hboxReplaced = this->_hitbox->bounds;
    hboxReplaced.x += this->_pos->vect.x;
    hboxReplaced.y += this->_pos->vect.y;
    if (hboxReplaced.contains(mousePos.x, mousePos.y)) {
        this->_drawable->sprite = Game->getSprite("button_play_select");
    } else {
        this->_drawable->sprite = Game->getSprite("button_play");
    }
}

void ECS::ButtonPlay::onClick()
{
    Game->loadWorld("game");
}
