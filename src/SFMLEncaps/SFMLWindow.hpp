/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef ECS_SFML_WINDOW_H
    #define ECS_SFML_WINDOW_H

    #include "Interfaces/IWindow.hpp"
    #include "SFMLCamera.hpp"
    #include "SFMLDrawable.hpp"
    #include "SFMLDrawableText.hpp"
    #include <filesystem>
    #include <memory>

    namespace ECS {

        class SFMLWindow : public IWindow {
            public:
                SFMLWindow(const std::string& title, ECS::Vector2Du size);
                ~SFMLWindow();
                bool open(const std::string& title, ECS::Vector2Du size) override;
                void close() override;
                void clear() override;
                void draw(ECS::IDrawable &drawable) override;
                void drawText(std::string text, unsigned int size, ECS::Vector2Df pos) override;
                void display() override;
                bool isOpen() override;
                const ECS::Vector2Du &getSize() override;
                void setSize(const ECS::Vector2Du &size) override;
                void setFramerate(unsigned int fps);

                void setCamera(std::shared_ptr<ICamera> camera) override;
                std::shared_ptr<ECS::ICamera> getCamera() override;

                bool isKeyPressed(ECS::Key key) override;
                bool isKeyJustPressed(ECS::Key key) override;
                bool isLeftMousePressed() override;
                bool isLeftMouseJustReleased() override;
                bool isLeftMouseJustPressed() override;
                bool isRightMousePressed() override;
                bool isRightMouseJustReleased() override;
                bool isRightMouseJustPressed() override;
                const ECS::Vector2Di &getMousePosition() override;
                const ECS::Vector2Di &getMouseTranslation() override;

            private:
                struct MouseButton {
                    bool pressed, hold, released = false;
                };

                sf::Event _event;
                sf::RenderWindow _window;
                std::shared_ptr<ICamera> _camera = nullptr;
                std::shared_ptr<IDrawableText> _text = nullptr;
                ECS::Vector2Du _size;

                ECS::Vector2Di _mousePosition;
                ECS::Vector2Di _mouseTranslation;

                MouseButton _leftMouse;
                MouseButton _rightMouse;

                std::map<sf::Keyboard::Key, bool> _keyPressed;
                std::map<sf::Keyboard::Key, bool> _lastKeyPressed;
        };

    } // namespace ECS

#endif // ECS_SFML_WINDOW_H

