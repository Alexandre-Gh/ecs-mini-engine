/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "SystemPluginManager.hpp"
#include <chrono>
#include <fstream>

ECS::SystemPluginManager::SystemPluginManager(std::string path)
{
    this->_assetsPath = path;
    this->_lastFolderTimestamp = std::filesystem::last_write_time(path + "/systems");  // Get initial folder timestamp
    this->setupSystemsFromFolder(path);
}

ECS::SystemPluginManager::~SystemPluginManager() {}

std::shared_ptr<ECS::ISystem> ECS::SystemPluginManager::getSystem(const std::string &key)
{
    if (_systems.count(key) == 0) {
        return nullptr;
    }
    return _systems[key]();
}

std::vector<std::shared_ptr<ECS::ISystem>> ECS::SystemPluginManager::getAllSystem(std::shared_ptr<ECS::IWindow>& winPtr)
{
    std::vector<std::pair<std::string, std::function<std::shared_ptr<ECS::ISystem>()>>> systemsVec(
        this->_systems.begin(), this->_systems.end());

    std::sort(systemsVec.begin(), systemsVec.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });

    std::vector<std::shared_ptr<ECS::ISystem>> list;
    for (auto &e : systemsVec) {
        auto s = e.second();
        if (s->doesNeedWindow()) {
            s->setWindow(winPtr);
        }
        list.push_back(s);
    }
    return list;
}

void ECS::SystemPluginManager::setupSystemsFromFolder(const std::string &path)
{
    if (!std::filesystem::exists(path + "/systems")) {
        return;
    }

    for (const auto& entry : std::filesystem::directory_iterator(path + "/systems")) {
        if (entry.path().extension() == getSharedLibraryExtension()) {
            void* handle = loadSharedLibrary(entry.path().string().c_str());
            if (!handle) {
                std::cerr << "Error loading shared object." << std::endl;
                continue;
            }

            auto createScript = (ECS::ISystem* (*)())getFunctionFromLibrary(handle, "createSystem");
            if (!createScript) {
                std::cerr << "Error finding symbol createSystem." << std::endl;
                unloadSharedLibrary(handle);
                continue;
            }

            this->_systems[entry.path().stem().string()] = [handle = handle, createScript]() -> std::shared_ptr<ECS::ISystem> {
                return std::shared_ptr<ECS::ISystem>(createScript());
            };

            std::cout << "Successfully loaded system: " << entry.path().stem().string() << std::endl;
        }
    }
}

bool ECS::SystemPluginManager::checkForFolderModifications()
{
    // Get the current folder's timestamp
    std::filesystem::file_time_type currentFolderTimestamp = std::filesystem::last_write_time(this->_assetsPath + "/systems");

    // Compare if the folder's timestamp has changed
    if (currentFolderTimestamp > _lastFolderTimestamp) {
        std::cout << "Modification detected in the systems folder. Reloading systems..." << std::endl;
        _lastFolderTimestamp = currentFolderTimestamp;  // Update the last known folder timestamp
        this->_systems.clear();  // Clear existing systems
        setupSystemsFromFolder(this->_assetsPath);  // Reload systems from folder
        return true;
    }

    return false;
}

// Platform-specific implementations

#ifdef _WIN32

// Windows-specific implementations
std::string ECS::SystemPluginManager::getSharedLibraryExtension() {
    return ".dll";
}

void* ECS::SystemPluginManager::loadSharedLibrary(const char* path) {
    return LoadLibrary(path);
}

void ECS::SystemPluginManager::unloadSharedLibrary(void* handle) {
    FreeLibrary(reinterpret_cast<HMODULE>(handle));
}

void* ECS::SystemPluginManager::getFunctionFromLibrary(void* handle, const char* funcName) {
    return reinterpret_cast<void*>(GetProcAddress(reinterpret_cast<HMODULE>(handle), funcName));
}

#else

// Linux/macOS specific implementations
std::string ECS::SystemPluginManager::getSharedLibraryExtension() {
    #ifdef __APPLE__
        return ".dylib";  // macOS
    #else
        return ".so";  // Linux
    #endif
}

void* ECS::SystemPluginManager::loadSharedLibrary(const char* path) {
    return dlopen(path, RTLD_LAZY | RTLD_GLOBAL);
}

void ECS::SystemPluginManager::unloadSharedLibrary(void* handle) {
    dlclose(handle);
}

void* ECS::SystemPluginManager::getFunctionFromLibrary(void* handle, const char* funcName) {
    return dlsym(handle, funcName);
}

#endif
