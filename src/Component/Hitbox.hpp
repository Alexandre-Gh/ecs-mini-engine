#ifndef HITBOX_HPP_
#define HITBOX_HPP_

#include "Types/Rect2D.hpp"

namespace ECS::Component {

    /**
    * Rectangle box for collisions/zone/etc...
    *
    * @param x X outset.
    * @param y Y outset.
    * @param w width.
    * @param h height.
    */
    struct Hitbox {
        ECS::Rect2Df bounds;
    };
}

#endif // HITBOX_HPP_
