/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef ECS_SFML_AUDIO_HPP
    #define ECS_SFML_AUDIO_HPP

    #include "Interfaces/IAudio.hpp"
    #include <SFML/Audio.hpp>

    namespace ECS {

        // SFMLAudio class that implements IAudio interface
        class SFMLAudio : public ECS::IAudio {
        public:
            SFMLAudio();
            ~SFMLAudio();

            bool loadFromFile(std::string filepath) override;
            void setVolume(const float &volume) override;
            const float &getVolume() override;
            void setLoop(bool loop) override;
            void setSpamable(bool spam) override;
            void play() override;
            void stop() override;

        private:
            sf::SoundBuffer _buffer;
            sf::Sound _sound;
            float _volume;
            bool _loop;
            bool _spamable;
        };

    } // namespace ECS

#endif // ECS_SFML_AUDIO_HPP
