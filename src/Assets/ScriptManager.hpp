/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef SCRIPT_MANAGER_HPP_
    #define SCRIPT_MANAGER_HPP_

    #include <filesystem>
    #include <memory>
    #include <unordered_map>
    #include <fstream>
    #include <iostream>
    #include <functional>

    #include "Component/Components.hpp"

    #ifdef _WIN32
        #include <windows.h>
    #else
        #include <dlfcn.h>
    #endif

    namespace ECS
    {
        /**
        * This class loads the scripts from the asset directory
        * All of the resource's key names correspond to the name of their files in the asset directory.
        *
        * The asset directory's structure cannot be modified.
        *
        */
        class ScriptManager {
            public:

                ScriptManager(std::string path);
                ~ScriptManager();

                /**
                * Returns a script wrapped in a shared_ptr, returns nullptr if not found.
                * @param key name of the script
                *
                * @return Script
                *
                * @warning This function should not necessarily be used as the engine already uses it in its
                * regular methods. For any prefab call, refer to script's methods or ECSManager's methods.
                *
                */
                std::shared_ptr<ECS::IScript> getScript(const std::string &key);

            private:
                std::unordered_map<std::string, std::function<std::shared_ptr<ECS::IScript>()>> _scripts;

                // Platform-specific functions for loading libraries
                std::string getSharedLibraryExtension();
                void* loadSharedLibrary(const char* path);
                void unloadSharedLibrary(void* handle);
                void* getFunctionFromLibrary(void* handle, const char* funcName);
        };
    }

#endif
