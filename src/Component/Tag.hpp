#ifndef TAG_HPP_
#define TAG_HPP_

#include <string>
#include <iostream>

namespace ECS::Component {

    /**
    * Tag value usable for entity labeling/categorisation
    * Usefull for entity differentiation when colliding for example
    *
    * @param name State name.
    */
    struct Tag {
        std::string value = "";
    };
}

#endif // TAG_HPP_
