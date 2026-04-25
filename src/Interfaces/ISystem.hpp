/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef I_SYSTEM_HPP
    #define I_SYSTEM_HPP

    #include "Managers/Registry.hpp"
    #include "Interfaces/IWindow.hpp"

    namespace ECS {

        /**
        * The interface for the Camera used in the engine
        *
        * The abstraction has to use it's own methods to make the camera work.
        * The abstraction of this interface will be managed by the Window abstraction.
        *
        */
        class ISystem {
        public:
            virtual ~ISystem() = default;

            virtual void update(ECS::Registry &R, double dt) = 0;
            virtual bool doesNeedWindow() = 0;
            virtual void setWindow(std::shared_ptr<ECS::IWindow>& winPtr) = 0;
        };

    } // namespace ECS

#endif // ECS_ICAMERA_H
