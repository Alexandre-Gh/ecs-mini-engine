#ifndef VELOCITY_HPP_
#define VELOCITY_HPP_

#include "Types/Vector2D.hpp"

namespace ECS::Component {

    /**
    * Velocity of entity
    *
    * @param x X speed.
    * @param y Y speed.
    */
    struct Velocity {
        ECS::Vector2Df vect;
    };
}

#endif // VELOCITY_HPP_
