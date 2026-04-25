#ifndef PARALLAX_HPP_
#define PARALLAX_HPP_

namespace ECS::Component {

    /**
    * Parallax movement for entity
    *
    * @param speed Speed of parallax, goes backwards if negative value.
    *
    * @warning Float values can sometimes not work, for onsistency, only use int values
    */
    struct Parallax {
        float speed = 0.5f;
    };
}

#endif // PARALLAX_HPP_
