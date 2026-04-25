#ifndef ACCELERATION_HPP_
#define ACCELERATION_HPP_

#include "Types/Vector2D.hpp"

namespace ECS::Component {

    /**
    * Acceleration of entity
    *
    * @param x X acceleration.
    * @param y Y acceleration.
    */
    struct Acceleration {
        ECS::Vector2Df vect;
    };
}

#endif // ACCELERATION_HPP_
