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

        class MovementSystem : public ECS::ISystem
        {
            public:
                MovementSystem() = default;
                ~MovementSystem() = default;

                void update(ECS::Registry &R, double dt) override;
                bool doesNeedWindow() override { return false; }
                void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) override {}

            private:

        };
    }