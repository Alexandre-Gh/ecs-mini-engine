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
        class Slider : public ECS::AScript
        {

            public:
                Slider() = default;
                ~Slider() = default;

                void onStart() override;
                void onUpdate() override;
                void onClick() override;

            private:
                std::shared_ptr<ECS::Component::Position> _pos;
                std::shared_ptr<ECS::Component::Tag> _tag;
                ECS::Vector2Df _initialPosition;
                ECS::Vector2Df _currentPosition;
                unsigned int _value = 100;
                bool _interacting = false;
        };
    }