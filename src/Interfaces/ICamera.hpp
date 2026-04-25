/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef I_CAMERA_H
    #define I_CAMERA_H

    #include "Types/Vector2D.hpp"
    #include "Types/Rect2D.hpp"

    namespace ECS {

        /**
        * The interface for the Camera used in the engine
        *
        * The abstraction has to use it's own methods to make the camera work.
        * The abstraction of this interface will be managed by the Window abstraction.
        *
        */
        class ICamera {
        public:
            virtual ~ICamera() = default;

            /**
            * Set the position of the camera
            * @param pos New position
            *
            */
            virtual void setPosition(const ECS::Vector2Df &pos) = 0;

            /**
            * Get the position of the camera
            * @return Position of the camera
            *
            */
            virtual const ECS::Vector2Df &getPosition() = 0;

            /**
            * Set the size of the camera
            * @param size New size of the camera
            *
            */
            virtual void setSize(const ECS::Vector2Du & size) = 0;

            /**
            * Get the size of the camera
            * @return Size of the camera
            *
            */
            virtual const ECS::Vector2Du &getSize() = 0;

            /**
            * Get the camera's hitbox bounds
            * @return Bounds of the camera
            *
            */
            virtual const ECS::Rect2Df &getBounds() = 0;

            /**
            * Set the zoom of the camera
            * @param zoom Zoom of the camera
            *
            */
            virtual void setZoom(float zoom) = 0;

            /**
            * Get the zoom of the camera
            * @return Zoom of the camera
            *
            */
            virtual float getZoom() const = 0;

            /**
            * Set the rotation of the camera
            * @param angle Rotation angle of the camera
            *
            */
            virtual void setRotation(float angle) = 0;

            /**
            * Get the rotation of the camera
            * @return Rotation angle of the camera
            *
            */
            virtual float getRotation() const = 0;

            /**
            * Apply the camera's effect based on it's parameters if necessary
            *
            */
            virtual void apply() const = 0;

            /**
            * Move the position of the camera by movement
            * @param movement Movement vector
            *
            */
            virtual void move(const ECS::Vector2Df &movement) = 0;
        };

    } // namespace ECS

#endif // ECS_ICAMERA_H
