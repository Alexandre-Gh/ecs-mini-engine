/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef AUDIO_MANAGER_HPP_
    #define AUDIO_MANAGER_HPP_

    #include <filesystem>
    #include <memory>
    #include <unordered_map>
    #include <fstream>
    #include <iostream>
    #include <functional>

    #include "Component/Components.hpp"
    #include "Interfaces/IAudio.hpp"

    namespace ECS
    {
        /**
        * This class loads the audios from the asset directory
        * All of the ressource's key names correspond to the name of their files in the asset directory.
        *
        * The asset directory's structure cannot be modified
        *
        */
        class AudioManager {
            public:

                AudioManager(std::string path);
                ~AudioManager();

                /**
                * Returns a audio, returns an empty one if not found
                * @param key name of the audio
                *
                * @return Audio
                *
                */
                std::shared_ptr<ECS::IAudio> getAudio(const std::string& key);

            private:
                std::unordered_map<std::string, std::shared_ptr<ECS::IAudio>> _audios;
                std::shared_ptr<ECS::IAudio> _defaultAudio;
        };
    }

#endif
