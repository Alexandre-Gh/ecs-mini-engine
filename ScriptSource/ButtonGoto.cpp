/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ButtonGoto.hpp"

extern "C" ECS::ButtonGoto *createScript()
{
    return new ECS::ButtonGoto();
}

void ECS::ButtonGoto::onStart()
{
    this->_pos = Game->getComponent<ECS::Component::Position>(_selfID);
    this->_drawable = Game->getComponent<ECS::Component::Drawable>(_selfID);
    this->_hitbox = Game->getComponent<ECS::Component::Hitbox>(_selfID);
    this->_tag = Game->getComponent<ECS::Component::Tag>(_selfID);
}

void ECS::ButtonGoto::onUpdate()
{
    ECS::Vector2Di mousePos = Game->getWindow()->getMousePosition();
    ECS::Rect2Df hboxReplaced = this->_hitbox->bounds;
    hboxReplaced.x += this->_pos->vect.x;
    hboxReplaced.y += this->_pos->vect.y;
    if (hboxReplaced.contains(mousePos.x, mousePos.y)) {
        this->_drawable->sprite = Game->getSprite("button_" + this->_tag->value + "_select");
    } else {
        this->_drawable->sprite = Game->getSprite("button_" + this->_tag->value);
    }
}

void ECS::ButtonGoto::onClick()
{
    int volume = Game->getGlobalVariable<unsigned int>("sfx_volume");
    auto snd = Game->getAudio("kick");
    snd->setVolume(volume);
    snd->play();
    Game->loadWorld(this->_tag->value);
}
