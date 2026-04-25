/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "SpriteManager.hpp"

ECS::SpriteManager::SpriteManager(std::string path)
{
    this->_defaultSprite = std::make_shared<ECS::SFMLDrawable>();
    if (!std::filesystem::exists(path + "/sprite")) {
        return;
    }
    std::string key;
    for (const auto &entry : std::filesystem::directory_iterator(path + "/sprite")) {
        if (entry.path().extension() == ".png" || entry.path().extension() == ".jpg") {
            key = entry.path().stem().string();
            this->_sprites[key] = std::make_shared<ECS::SFMLDrawable>();
            if (this->_sprites[key]->loadFromFile(entry.path().string())) {
                std::cout << "Successfully loaded sprite: " << key << std::endl;
                continue;
            }
            std::cerr << "Failed to load sprite: " << key << std::endl;
        }
    }
}

ECS::SpriteManager::~SpriteManager()
{

}

std::shared_ptr<ECS::IDrawable> ECS::SpriteManager::getSprite(const std::string& key) {
    auto it = _sprites.find(key);
    if (it != _sprites.end()) {
        return it->second->clone();
    }
    return _defaultSprite->clone();
}