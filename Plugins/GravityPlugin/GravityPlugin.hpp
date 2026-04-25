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

        class GravitySystem : public ECS::ISystem
        {
            public:
                GravitySystem() = default;
                ~GravitySystem() = default;

                void update(ECS::Registry &R, double dt) override;
                bool doesNeedWindow() override { return false; }
                void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) override {}

            private:
                double _g = 9.81f;
        };
    }