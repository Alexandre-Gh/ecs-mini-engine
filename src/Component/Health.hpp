#ifndef HEALTH_HPP_
#define HEALTH_HPP_

namespace ECS::Component {

    /**
    * Health information for component
    *
    * @param health Health value
    *
    */
    struct Health {
        int health = 1;
    };
}

#endif // HEALTH_HPP_
