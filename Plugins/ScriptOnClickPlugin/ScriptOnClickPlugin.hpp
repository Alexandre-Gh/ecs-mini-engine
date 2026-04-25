/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#pragma once

    #include "Interfaces/ISystem.hpp"

    namespace ECS
    {

        class ScriptOnClickSystem : public ECS::ISystem
        {
            public:
                ScriptOnClickSystem() = default;
                ~ScriptOnClickSystem() = default;

                void update(ECS::Registry &R, double dt) override;
                bool doesNeedWindow() override { return true; }
                void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) override { this->_window = winPtr; }

            private:
                std::shared_ptr<ECS::IWindow> _window;
                ECS::Vector2Di _mousePos;

        };
    }