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
        class ButtonOption : public ECS::AScript
        {

            public:
                ButtonOption() = default;
                ~ButtonOption() = default;

                void onStart() override;
                void onUpdate() override;
                void onClick() override;

            private:
                std::shared_ptr<ECS::Component::Position> _pos;
                std::shared_ptr<ECS::Component::Drawable> _drawable;
                std::shared_ptr<ECS::Component::Hitbox> _hitbox;

        };
    }