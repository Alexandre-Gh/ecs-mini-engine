/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "AnimatePlugin.hpp"
#include "Component/Animation.hpp"
#include "Component/Drawable.hpp"

extern "C" ECS::AnimatePlugin *createSystem()
{
    return new ECS::AnimatePlugin();
}

void ECS::AnimatePlugin::update(ECS::Registry &R, double dt)
{
    std::vector<ECS::entity_id> allEntities = R.getEntitiesWithComponent<ECS::Component::Animation>();
    ECS::Vector2Du size;
    for (auto &entity : allEntities) {
        auto anim = R.getComponent<ECS::Component::Animation>(entity);
        auto drawable = R.getComponent<ECS::Component::Drawable>(entity);
        if (drawable != nullptr) {
            anim->currentFps++;
            if (!anim->animating) {
                anim->animating = true;
                drawable->sprite->setTextureRect(anim->rect);
                if (drawable->center) {
                    ECS::Vector2Df origin((float)anim->rect.w / 2, (float)anim->rect.h / 2);
                    drawable->sprite->setOrigin(origin);
                }
                continue;
            }
            if (anim->currentFps < anim->fps) {
                drawable->sprite->setTextureRect(anim->rect);
                continue;
            }
            anim->currentFps = 0;
            size = drawable->sprite->getTextureSize();
            anim->rect.x += anim->rect.w;
            if (anim->rect.x >= size.x) {
                if (anim->destroyAtEnd) {
                    R.destroyEntity(entity);
                    continue;
                }
                anim->rect.x = 0;
            }
            drawable->sprite->setTextureRect(anim->rect);
        }
    }
}
