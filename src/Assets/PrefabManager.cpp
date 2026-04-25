/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "PrefabManager.hpp"

ECS::PrefabManager::PrefabManager(std::string path)
{
    if (!std::filesystem::exists(path + "/prefab")) {
        return;
    }
    for (const auto& entry : std::filesystem::directory_iterator(path + "/prefab")) {
        std::string prefabName = entry.path().stem().string();
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            loadPrefab(entry.path().string(), prefabName);
            std::cout << "Successfully loaded prefab: " << prefabName << std::endl;
            continue;
        }
        std::cerr << "Failed to load prefab: " << prefabName << std::endl;
    }
}

ECS::PrefabManager::~PrefabManager()
{

}

const nlohmann::json& ECS::PrefabManager::getPrefab(const std::string& key) const {
    auto it = _prefabs.find(key);
    if (it != _prefabs.end()) {
        return it->second;
    }
    static nlohmann::json defaultJson;
    return defaultJson; // Return empty json object if not found
}

void ECS::PrefabManager::loadPrefab(const std::string& filePath, const std::string& prefabName)
{
    std::ifstream file(filePath);
    if (file.is_open()) {
        nlohmann::json prefabData;
        file >> prefabData;
        _prefabs[prefabName] = prefabData; // Store the prefab data by its name
    } else {
        std::cerr << "Failed to load prefab from file: " << filePath << std::endl;
    }
}