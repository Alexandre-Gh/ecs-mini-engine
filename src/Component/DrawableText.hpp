#ifndef DRAWABLE_TEXT_HPP_
    #define DRAWABLE_TEXT_HPP_

    #include <string>

    namespace ECS::Component {

        /**
        * Displayable text on the screen
        *
        * @param text Text
        * @param size Size of the text
        * @param center If true, the sprite will be centered based on it's position
        */
        struct DrawableText {
            std::string text = "";
            unsigned int size = 16;
            bool center = false;
        };
    }

#endif // DRAWABLE_TEXT_HPP_
