/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef I_SCRIPT_H_
    #define I_SCRIPT_H_

    #include "../Entity.hpp"

    namespace ECS
    {
        class ECSManager;

        /**
        * Interface for script classes
        *
        */
        class IScript
        {
            public:
                virtual ~IScript() = default;
                virtual void onStart() = 0;
                virtual void onUpdate() = 0;
                virtual void onCollision(ECS::entity_id id) = 0;
                virtual void onClick() = 0;
                virtual void onEvent(std::string event) = 0;
                virtual void onEnterCamera() = 0;
                virtual void onExitCamera() = 0;
                virtual bool setEcsManager(ECS::ECSManager* ecsManager) = 0;
                virtual void setEntityID(ECS::entity_id id) = 0;
        };
    }

#endif