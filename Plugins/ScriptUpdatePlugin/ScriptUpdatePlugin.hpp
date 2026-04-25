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

        class ScriptUpdateSystem : public ECS::ISystem
        {
            public:
                ScriptUpdateSystem() = default;
                ~ScriptUpdateSystem() = default;

                void update(ECS::Registry &R, double dt) override;
                bool doesNeedWindow() override { return false; }
                void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) override {}

            private:

        };
    }