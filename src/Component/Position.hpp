#ifndef POSITION_HPP_
#define POSITION_HPP_

#include "Types/Vector2D.hpp"

namespace ECS::Component {

    /**
    * Position inside world space
    *
    * @param x X position.
    * @param y Y position.
    */
    struct Position {
        ECS::Vector2Df vect;
    };
}

#endif // POSITION_HPP_
