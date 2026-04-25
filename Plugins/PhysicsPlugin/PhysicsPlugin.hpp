/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#pragma once

    #include "Interfaces/ISystem.hpp"
    #include "Component/RigidBody.hpp"
    #include "Component/Position.hpp"
    #include "Component/Velocity.hpp"
    #include "Component/Hitbox.hpp"

    namespace ECS
    {

        class PhysicsSystem : public ECS::ISystem
        {
            public:
                PhysicsSystem() = default;
                ~PhysicsSystem() = default;

                void update(ECS::Registry &R, double dt) override;
                bool doesNeedWindow() override { return false; }
                void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) override {}

            private:
                void adjustVelocityForBounce(
                    std::shared_ptr<ECS::Component::Position> aPos,
                    std::shared_ptr<ECS::Component::Velocity> aVel,
                    std::shared_ptr<ECS::Component::Position> bPos,
                    std::shared_ptr<ECS::Component::Velocity> bVel,
                    ECS::Rect2Df aFutureBounds,
                    ECS::Rect2Df bFutureBounds,
                    std::shared_ptr<ECS::Component::RigidBody> aRb,
                    std::shared_ptr<ECS::Component::RigidBody> bRb,
                    float dt);
        };
    }