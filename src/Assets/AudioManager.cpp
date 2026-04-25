/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "AudioManager.hpp"
#include "SFMLEncaps/SFMLAudio.hpp"

ECS::AudioManager::AudioManager(std::string path)
{
    this->_defaultAudio = std::make_shared<ECS::SFMLAudio>();
    if (!std::filesystem::exists(path + "/audio")) {
        return;
    }
    std::string key;
    for (const auto &entry : std::filesystem::directory_iterator(path + "/audio")) {
        if (entry.path().extension() == ".mp3" || entry.path().extension() == ".ogg") {
            key = entry.path().stem().string();
            this->_audios[key] = std::make_shared<ECS::SFMLAudio>();
            if (this->_audios[key]->loadFromFile(entry.path().string())) {
                std::cout << "Successfully loaded audio: " << key << std::endl;
                continue;
            }
            std::cerr << "Failed to load audio: " << key << std::endl;
        }
    }
}

ECS::AudioManager::~AudioManager()
{

}

std::shared_ptr<ECS::IAudio> ECS::AudioManager::getAudio(const std::string& key) {
    auto it = _audios.find(key);
    if (it != _audios.end()) {
        return it->second;
    }
    return _defaultAudio;
}