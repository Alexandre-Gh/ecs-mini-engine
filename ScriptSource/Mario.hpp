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
        class Mario : public ECS::AScript
        {

            public:
                Mario() = default;
                ~Mario() = default;

                void onStart() override;
                void onUpdate() override;
                void onCollision(ECS::entity_id id) override;
                void onClick() override {};
                void onEnterCamera() override {} 
                void onExitCamera() override {} 

                void chooseAnimation();
                void movement();
                void cameraFollow();
                void applyCameraShake();
                void playSound(std::string name);
                void die();

            private:
                enum Actions {
                    Jump = 0,
                    Left = 1,
                    Right = 2,
                    Run = 3,
                };

                std::unordered_map<Actions, bool> _actions;
                std::shared_ptr<ECS::Component::Position> _pos;
                std::shared_ptr<ECS::Component::Velocity> _vel;
                std::shared_ptr<ECS::Component::Drawable> _draw;
                std::shared_ptr<ECS::Component::Acceleration> _acc;
                std::shared_ptr<ECS::Component::RigidBody> _rigidbody;

                float _prevVelocityX = 0;
                bool _isDead = false;
                bool _isVictory = false;
                double _coyoteTimeDelay = 0.2f;
                float _deathCooldown = 3;
                std::string _currentSpriteName;
                float _shakeIntensity = 0;
        };
    }