#ifndef DRAWABLE_HPP_
#define DRAWABLE_HPP_

#include <memory>
#include "Interfaces/IDrawable.hpp"

namespace ECS::Component {

    /**
    * Visual for entity
    *
    * @param sprite Sprite.
    * @param center If true, the sprite will be centered based on it's position
    */
    struct Drawable {
        std::shared_ptr<ECS::IDrawable> sprite;
        bool center = false;
    };
}

#endif // DRAWABLE_HPP_
