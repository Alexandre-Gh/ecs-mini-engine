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
        class WaveScript : public ECS::AScript
        {

            public:
                WaveScript() = default;
                ~WaveScript() = default;

                void onStart() override;
                void onUpdate() override;
                void onCollision(ECS::entity_id id) override;
                void onClick() override {}
                void onEnterCamera() override {} 
                void onExitCamera() override {} 

            private:

                std::shared_ptr<ECS::Component::Position> pos;
                std::shared_ptr<ECS::Component::Velocity> vel;
                int direction = 1;
                double cooldown = 0.7f;
        };
    }