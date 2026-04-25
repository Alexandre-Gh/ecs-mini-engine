/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef I_WINDOW_HPP_
    #define I_WINDOW_HPP_

    #include "Types/Vector2D.hpp"
    #include "Types/Inputs.hpp"
    #include "ICamera.hpp"
    #include "IDrawable.hpp"
    #include "IDrawableText.hpp"

    namespace ECS
    {
        /**
        * The interface for the window used in the engine
        * It is both responsible for window management as well as input management
        *
        * The abstraction has to use it's own methods to make the window work.
        *
        */
        class IWindow
        {
            public:
                virtual ~IWindow() = default;

                /**
                * Opens the window of a certain size
                * @param title Name of the window
                * 
                * @param size Size of the window
                *
                * @return True if open successfully, False if not
                *
                */
                virtual bool open(const std::string& title, ECS::Vector2Du size) = 0;

                /**
                * Close the window
                *
                */
                virtual void close() = 0;

                /**
                * Clears the window's graphical content
                *
                */
                virtual void clear() = 0;

                /**
                * Draws a IDrawable on the window
                * @param drawable Drawable to draw on the window
                *
                */
                virtual void draw(ECS::IDrawable &drawable) = 0;

                /**
                * Draws a IDrawableText on the window
                * @param drawable IDrawableText to draw on the window
                *
                */
                virtual void drawText(std::string text, unsigned int size, ECS::Vector2Df pos) = 0;

                /**
                * Displays all the IDrawables that have been drawn using the draw method
                *
                */
                virtual void display() = 0;

                /**
                * Checks if the window is open or not
                * @return True if open, false is not
                *
                */
                virtual bool isOpen() = 0;

                /**
                * Get the size of the window
                * @return Window size
                *
                */
                virtual const ECS::Vector2Du &getSize() = 0;

                /**
                * Set the size of the window
                * @param size New size of the window
                *
                */
                virtual void setSize(const ECS::Vector2Du &size) = 0;

                /**
                * Set the framerate of the window
                * @param fps New framerate
                *
                */
                virtual void setFramerate(unsigned int fps) = 0;

                /**
                * Set the ICamera abstraction that will be used by the window
                * @param camera Shared pointer of the ICamera object
                *
                */
                virtual void setCamera(std::shared_ptr<ICamera> camera) = 0;

                /**
                * Get the ICamera used by the window
                * @return Shared pointer of the ICamera object
                *
                */
                virtual std::shared_ptr<ICamera> getCamera() = 0;

                /**
                * Checks if a key is pressed or not
                * @param key Key value to check
                * 
                * @return True if pressed, False if not
                *
                */
                virtual bool isKeyPressed(ECS::Key key) = 0;

                /**
                * Checks if a key was pressed this frame or not
                * @param key Key value to check
                * 
                * @return True if just pressed, False if not
                *
                */
                virtual bool isKeyJustPressed(ECS::Key key) = 0;

                /**
                * Checks if the left mouse button is pressed or not
                *
                * @return True if pressed, False if not
                *
                */
                virtual bool isLeftMousePressed() = 0;

                /**
                * Checks if the left mouse button was just released or not
                *
                * @return True if just released, False if not
                *
                */
                virtual bool isLeftMouseJustReleased() = 0;

                /**
                * Checks if the left mouse button was just pressed or not
                *
                * @return True if just pressed, False if not
                *
                */
                virtual bool isLeftMouseJustPressed() = 0;

                /**
                * Checks if the right mouse button is pressed or not
                *
                * @return True if pressed, False if not
                *
                */
                virtual bool isRightMousePressed() = 0;

                /**
                * Checks if the right mouse button was just released or not
                *
                * @return True if just released, False if not
                *
                */
                virtual bool isRightMouseJustReleased() = 0;

                /**
                * Checks if the right mouse button was just pressed or not
                *
                * @return True if pressed, False if not
                *
                */
                virtual bool isRightMouseJustPressed() = 0;

                /**
                * Returns the position of the mouse in the game world
                *
                * @return Position of the mouse in the game world
                *
                */
                virtual const ECS::Vector2Di &getMousePosition() = 0;

                /**
                * Returns the translation of the mouse in the game world
                *
                * @return Translation vector of the mouse in the game world
                *
                */
                virtual const ECS::Vector2Di &getMouseTranslation() = 0;

        };
    }

#endif