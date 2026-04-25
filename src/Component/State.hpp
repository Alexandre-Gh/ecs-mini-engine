#ifndef STATE_HPP_
#define STATE_HPP_

#include <string>

namespace ECS::Component {

    /**
    * State value usable for StateMachine or simply indicating a state
    *
    * @param name State name.
    */
    struct State {
        std::string value = "";
    };
}

#endif // STATE_HPP_
