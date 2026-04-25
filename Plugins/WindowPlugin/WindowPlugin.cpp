/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "WindowPlugin.hpp"
#include "Component/Position.hpp"
#include "Component/Drawable.hpp"

extern "C" ECS::WindowPlugin *createSystem()
{
    return new ECS::WindowPlugin();
}

void ECS::WindowPlugin::update(ECS::Registry &R, double dt)
{

}
