#ifndef SPRITESHEET_HPP_
#define SPRITESHEET_HPP_

#include <iostream>

namespace ECS::Component {

    /**
    * Spritesheet info for selecting Sprite part on One line
    *
    * @param nbrOfState nbr of different states avaliable.
    * @param state state selected.
    * 
    * @warning THIS COMPONENT IS NOT IMPLEMENTED OR FUNCTIONAL
    */
    struct SpriteSheet {
        int nbrOfState;
        int state;
    };
}

#endif // SPRITESHEET_HPP_
