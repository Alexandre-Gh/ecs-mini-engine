/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#pragma once

    #include "Interfaces/ISystem.hpp"
    #include <chrono>

    namespace ECS
    {

        class MetrixPlugin : public ECS::ISystem
        {
            public:
                MetrixPlugin() = default;
                ~MetrixPlugin() = default;

                void update(ECS::Registry &R, double dt) override;
                bool doesNeedWindow() override { return true; }
                void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) override { this->_window = winPtr; }

            private:
                std::shared_ptr<ECS::IWindow> _window;
                bool _active = false;
                int _frameCount;
                unsigned int _fps;
                std::chrono::high_resolution_clock::time_point _lastTime;
        };
    }