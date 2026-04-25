/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#pragma once

    #include "Interfaces/ISystem.hpp"
    #include <unordered_set>

    namespace ECS
    {

        class ScriptOnCameraSystem : public ECS::ISystem
        {
            public:
                ScriptOnCameraSystem() = default;
                ~ScriptOnCameraSystem() = default;

                void update(ECS::Registry &R, double dt) override;
                bool doesNeedWindow() override { return true; }
                void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) override;

            private:
                std::shared_ptr<ECS::ICamera> _camera;
                std::unordered_set<ECS::entity_id> _entitiesInView;
                const ECS::Registry* _lastRegistry = nullptr;
        };
    }