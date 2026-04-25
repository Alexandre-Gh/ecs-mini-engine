/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef SYSTEM_PLUGIN_MANAGER_HPP_
    #define SYSTEM_PLUGIN_MANAGER_HPP_

    #include <filesystem>
    #include <memory>
    #include <unordered_map>
    #include <fstream>
    #include <iostream>
    #include <functional>
    #include <chrono>

    #include "Interfaces/ISystem.hpp"

    #ifdef _WIN32
        #include <windows.h>
    #else
        #include <dlfcn.h>
    #endif

    namespace ECS
    {
        class SystemPluginManager {
            public:

                SystemPluginManager(std::string path);
                ~SystemPluginManager();

                std::shared_ptr<ECS::ISystem> getSystem(const std::string &key);
                std::vector<std::shared_ptr<ECS::ISystem>> getAllSystem(std::shared_ptr<ECS::IWindow>& winPtr);
                void setupSystemsFromFolder(const std::string &path);
                bool checkForFolderModifications();

            private:
                std::unordered_map<std::string, std::function<std::shared_ptr<ECS::ISystem>()>> _systems;
                std::string _assetsPath;
                std::filesystem::file_time_type _lastFolderTimestamp;

                std::string getSharedLibraryExtension();
                void* loadSharedLibrary(const char* path);
                void unloadSharedLibrary(void* handle);
                void* getFunctionFromLibrary(void* handle, const char* funcName);
        };
    }

#endif
