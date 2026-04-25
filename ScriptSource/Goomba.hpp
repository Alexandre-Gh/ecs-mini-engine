/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#pragma once

    #include "Script/AScript.hpp"

    namespace ECS
    {

        //MAKE SURE TO MODIFY THE NAME OF THE CLASS WITH AN UNIQUE NAME FOR EACH SCRIPT, OTHERWISE IT WONT WORK
        //You can name it the same of your script file every time to avoid confusion
        class Goomba : public ECS::AScript
        {

            public:
                Goomba() = default;
                ~Goomba() = default;

                void onStart() override;
                void onUpdate() override;
                void onEvent(std::string event) override;
                void onCollision(ECS::entity_id id) override;
                void onEnterCamera() override;

            private:
                std::shared_ptr<ECS::Component::Velocity> _vel;
                std::shared_ptr<ECS::Component::Drawable> _drawable;
                int _currentDirection;
                float _deathCoolDown = 0.5f;
                bool _isDead = false;
                bool _active = false;
        };
    }