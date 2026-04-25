#ifndef ANIMATION_HPP_
#define ANIMATION_HPP_

#include "Types/Rect2D.hpp"

namespace ECS::Component {

    /**
    * Animation rect of entity
    *
    * @param rect Frame for sprite.
    * @param fps Frame per second.
    * @param destroyAtEnt If true, the entity will automatically be destroyed at the end of the animation, perfect for particles
    */
    struct Animation {
        ECS::Rect2Di rect;
        int fps;
        int currentFps = 0;
        bool animating = false;
        bool destroyAtEnd = false;
    };
}

#endif // ANIMATION_HPP_
