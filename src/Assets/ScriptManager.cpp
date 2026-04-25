/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "ScriptManager.hpp"

ECS::ScriptManager::ScriptManager(std::string path)
{
    if (!std::filesystem::exists(path + "/script")) {
        return;
    }
    for (const auto& entry : std::filesystem::directory_iterator(path + "/script")) {
        if (entry.path().extension() == getSharedLibraryExtension()) {
            // Load the shared object
            void* handle = loadSharedLibrary(entry.path().string().c_str()
);
            if (!handle) {
                std::cerr << "Error loading shared object." << std::endl;
                continue;
            }

            // Get the createScript function
            auto createScript = (ECS::IScript* (*)())getFunctionFromLibrary(handle, "createScript");
            if (!createScript) {
                std::cerr << "Error finding symbol createScript." << std::endl;
                unloadSharedLibrary(handle);
                continue;
            }

            // Store the script in the map using std::shared_ptr
            this->_scripts[entry.path().stem().string()] = [handle = handle, createScript]() -> std::shared_ptr<ECS::IScript> {
                return std::shared_ptr<ECS::IScript>(createScript());
            };
            std::cout << "Successfully loaded script: " << entry.path().stem().string() << std::endl;
        }
    }
}

ECS::ScriptManager::~ScriptManager()
{
    // Optionally, you can add cleanup here if you need to unload libraries explicitly.
}

std::shared_ptr<ECS::IScript> ECS::ScriptManager::getScript(const std::string &key)
{
    if (_scripts.count(key) == 0) {
        return nullptr;
    }
    auto s = _scripts[key]();
    return s;
}

// Platform-specific implementations

#ifdef _WIN32

// Windows-specific implementations
std::string ECS::ScriptManager::getSharedLibraryExtension() {
    return ".dll";
}

void* ECS::ScriptManager::loadSharedLibrary(const char* path) {
    return LoadLibrary(path);
}

void ECS::ScriptManager::unloadSharedLibrary(void* handle) {
    FreeLibrary(reinterpret_cast<HMODULE>(handle));
}

void* ECS::ScriptManager::getFunctionFromLibrary(void* handle, const char* funcName) {
    return reinterpret_cast<void*>(GetProcAddress(reinterpret_cast<HMODULE>(handle), funcName));
}

#else

// Linux/macOS specific implementations
std::string ECS::ScriptManager::getSharedLibraryExtension() {
    #ifdef __APPLE__
        return ".dylib";  // macOS
    #else
        return ".so";  // Linux
    #endif
}

void* ECS::ScriptManager::loadSharedLibrary(const char* path) {
    return dlopen(path, RTLD_LAZY | RTLD_GLOBAL);
}

void ECS::ScriptManager::unloadSharedLibrary(void* handle) {
    dlclose(handle);
}

void* ECS::ScriptManager::getFunctionFromLibrary(void* handle, const char* funcName) {
    return dlsym(handle, funcName);
}

#endif
