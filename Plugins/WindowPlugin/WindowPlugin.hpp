/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#pragma once

    #include "Interfaces/ISystem.hpp"
    #include "SFMLEncaps/SFMLWindow.hpp"

    namespace ECS
    {

        class WindowPlugin : public ECS::ISystem
        {
            public:
                WindowPlugin() = default;
                ~WindowPlugin() = default;

                void update(ECS::Registry &R, double dt) override;
                bool doesNeedWindow() override { return true; }
                void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) override {
                    if (winPtr == nullptr) {
                        winPtr = std::make_shared<ECS::SFMLWindow>("Rtype", ECS::Vector2Du{1600, 900});
                    }
                }

            private:
                std::shared_ptr<ECS::IWindow> _window;
        };
    }