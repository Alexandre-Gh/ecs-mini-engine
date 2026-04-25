/*
** EPITECH PROJECT, 2024
** SystemManager
** File description:
** System Manager
*/

#include "SystemManager.hpp"

ECS::SystemManager::SystemManager(std::shared_ptr<ECS::IWindow>& winPtr)
{
    this->_systemPluginManager = std::make_unique<ECS::SystemPluginManager>("./assets");
    this->_lastTime = std::chrono::steady_clock::now();
    this->_systems = this->_systemPluginManager->getAllSystem(winPtr);
    this->_winPtr = winPtr;
}

ECS::SystemManager::~SystemManager()
{

}

void ECS::SystemManager::runAllSystems(ECS::Registry &R)
{
    auto currentTime = std::chrono::steady_clock::now();
    std::chrono::duration<float> delta = currentTime - _lastTime;
    _lastTime = currentTime;
    this->_dt = delta.count();

    if (this->_systemPluginManager->checkForFolderModifications()) {
        this->_systems = this->_systemPluginManager->getAllSystem(this->_winPtr);
    }

    for (auto &system : this->_systems) {
        system->update(R, this->_dt);
    }
}

double ECS::SystemManager::getDeltaTime()
{
    return this->_dt;
}
