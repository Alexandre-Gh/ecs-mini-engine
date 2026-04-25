#ifndef SCRIPT_HPP_
#define SCRIPT_HPP_

#include <memory>
#include "Script/IScript.hpp"
#include <iostream>

namespace ECS::Component {

    /**
    * Scripting on entity
    *
    * @param name Script name.
    */
    struct Script {
        std::shared_ptr<ECS::IScript> content = nullptr;
        bool hasStarted = false;
    };
}

#endif // SCRIPT_HPP_
