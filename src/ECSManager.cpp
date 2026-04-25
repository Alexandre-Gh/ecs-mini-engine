/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** main
*/

#include "ECSManager.hpp"
#include "SFMLEncaps/SFMLWindow.hpp"
#include "ErrorException.hpp"
#include "JsonToComponentFactory.hpp"
#include <iostream>
#include <fstream>

ECS::ECSManager::ECSManager(const std::string &name, const std::string &assetPath)
{
    this->_assetPath = assetPath;
    this->_window = nullptr;
    this->_currentRegistry = nullptr;
    this->_systemManager = std::make_unique<SystemManager>(this->_window);
    this->_globalData = std::make_unique<GlobalDataManager>();
    this->_jsonToCompFactory = std::make_unique<ECS::JsonToComponentFactory>(this);
    this->_audioManager = std::make_unique<AudioManager>(assetPath);
    this->_prefabManager = std::make_unique<PrefabManager>(assetPath);
    this->_scriptManager = std::make_unique<ScriptManager>(assetPath);
    this->_spriteManager = std::make_unique<SpriteManager>(assetPath);
}

ECS::ECSManager::~ECSManager()
{
    for (auto &world : this->worlds) {
        for (auto &entity : world.second->getAllEntities()) {
            world.second->removeAllComponents(entity);
        }
    }
}

void ECS::ECSManager::createWorld(const std::string& worldName)
{
    worlds[worldName] = std::make_shared<Registry>();
    _currentRegistry = worlds[worldName];
}

void ECS::ECSManager::changeWorld(const std::string& worldName)
{
    if (worlds.count(worldName) != 0) {
        _currentRegistry = worlds[worldName];
    }
}

void ECS::ECSManager::loadWorld(const std::string& filePath)
{
    std::ifstream file(this->_assetPath + "/world/" + filePath + ".json");
    if (!file.is_open()) {
        std::cerr << "Failed to open world file: " << filePath << std::endl;
        return;
    }
    nlohmann::json worldData;
    file >> worldData;
    std::string worldName = worldData.value("name", "default_world");
    this->createWorld(worldName);
    this->loadEntitiesFromJson(worldData);
}

void ECS::ECSManager::loadEntitiesFromJson(const nlohmann::json& worldData)
{
    const auto& entities = worldData["entities"];
    for (const auto& entityData : entities) {
        std::string prefabName = entityData["prefab"];
        if (entityData.contains("components")) {
            instantiatePrefab(prefabName, entityData["components"]);
        } else {
            instantiatePrefab(prefabName, nlohmann::json{});
        }
    }
    if (worldData.contains("unit_metric")) {
        int unitMetric = worldData["unit_metric"].get<int>();
        auto allEntities = this->getCurrentRegistry().getEntitiesWithComponent<ECS::Component::Position>();
        for (auto &entity : allEntities) {
            auto pos = this->getCurrentRegistry().getComponent<ECS::Component::Position>(entity);
            if (pos) {
                pos->vect *= unitMetric;
            }
        }
    }
}

ECS::entity_id ECS::ECSManager::instantiatePrefab(const std::string& prefabName, const nlohmann::json& overrideData)
{
    // Retrieve the prefab from AssetStorage
    const nlohmann::json& prefabData = this->_prefabManager->getPrefab(prefabName);
    if (prefabData.empty()) {
        std::cerr << "Prefab " << prefabName << " not found!" << std::endl;
        return -1;
    }
    // Create the entity
    entity_id id = this->_currentRegistry->createEntity();
    // Apply components from prefab, allowing overrides from overrideData
    for (const auto& compData : prefabData.items()) {
        const std::string& componentName = compData.key();
        nlohmann::json componentValues = compData.value();
        // Check for override data
        if (!overrideData.empty() && overrideData.contains(componentName)) {
            componentValues.merge_patch(overrideData[componentName]);
        }
        this->_jsonToCompFactory->setComponentFromJson(id, componentName, componentValues);
    }
    return id;
}

void ECS::ECSManager::runSystems()
{
    if (_currentRegistry) {
        _systemManager->runAllSystems(*_currentRegistry);
    }
}

void ECS::ECSManager::update()
{
    this->_events.clear();
    this->runSystems();
    this->_dt = this->_systemManager->getDeltaTime();
}

ECS::Registry& ECS::ECSManager::getCurrentRegistry()
{
    if (!_currentRegistry) {
        throw ErrorException("No world loaded.");
    }
    return *_currentRegistry;
}

const ECS::entity_id &ECS::ECSManager::createEntity()
{
    return this->getCurrentRegistry().createEntity();
}

ECS::entity_id ECS::ECSManager::createEntityFromPrefab(const std::string& prefabName)
{
    return this->instantiatePrefab(prefabName, nlohmann::json{});
}

void ECS::ECSManager::destroyEntity(const entity_id &id)
{
    this->getCurrentRegistry().destroyEntity(id);
    this->getCurrentRegistry().removeAllComponents(id);
}

std::shared_ptr<ECS::IWindow> ECS::ECSManager::getWindow()
{
    return this->_window;
}

void ECS::ECSManager::setWindow(std::shared_ptr<ECS::IWindow> newWindow)
{
    this->_window = newWindow;
}

const double &ECS::ECSManager::getDeltaTime()
{
    return this->_dt;
}

