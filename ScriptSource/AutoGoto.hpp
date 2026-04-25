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
        class AutoGoto : public ECS::AScript
        {

            public:
                AutoGoto() = default;
                ~AutoGoto() = default;

                void onStart() override;
                void onUpdate() override;

            private:
                double _cooldown = 5;
                std::shared_ptr<ECS::Component::Tag> _tag;

        };
    }