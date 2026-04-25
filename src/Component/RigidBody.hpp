#ifndef RIGIDBODY_HPP_
#define RIGIDBODY_HPP_

namespace ECS::Component {

    /**
    * Physics information for component
    *
    * @param gravityScale impact scale of the gravity
    * @param mass mass of the object
    * @param bounce defines if the entity acts like a wall for other entities
    *
    */
    struct RigidBody {
        double gravityScale, mass;
        bool bounce;
    };
}

#endif // RIGIDBODY_HPP_
