/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef ECS_I_AUDIO_H
    #define ECS_I_AUDIO_H

    #include "Types/Vector2D.hpp"

    namespace ECS {

        /**
        * The interface for Audio assets used in the engine
        *
        * The abstraction has to use it's own methods to make the asset work.
        *
        */
        class IAudio {
        public:
            virtual ~IAudio() = default;

            /**
            * Loads the audio from a filepath
            * @param filepath filepath of the audio
            *
            * @return was the audio created properly.
            *
            */
            virtual bool loadFromFile(std::string filepath) = 0;

            /**
            * Set the volume of the audio
            * @param volume volume of the audio
            *
            */
            virtual void setVolume(const float &volume) = 0;

            /**
            * Get the volume of the audio
            *
            * @return volume of the audio
            *
            */
            virtual const float &getVolume() = 0;

            /**
            * Sets if the audio loops.
            * @param loop audio loops
            *
            */
            virtual void setLoop(bool loop) = 0;

            /**
            * Sets if the audio can be played while it's already playing
            * @param spam audio can be played when playing
            *
            */
            virtual void setSpamable(bool spam) = 0;

            /**
            * Play the audio
            *
            */
            virtual void play() = 0;

            /**
            * Stops the audio
            *
            */
            virtual void stop() = 0;
        };

    } // namespace ECS

#endif // ECS_IDRAWABLE_H
