/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef PREFAB_MANAGER_HPP_
    #define PREFAB_MANAGER_HPP_

    #include <filesystem>
    #include <memory>
    #include <unordered_map>
    #include <fstream>
    #include <iostream>
    #include <functional>

    #include "json.hpp"
    #include "Component/Components.hpp"

    namespace ECS
    {
        /**
        * This class loads the prefabs from the asset directory
        * All of the ressource's key names correspond to the name of their files in the asset directory.
        *
        * The asset directory's structure cannot be modified
        *
        */
        class PrefabManager {
            public:

                PrefabManager(std::string path);
                ~PrefabManager();

                /**
                * Returns a prefab's json configuration, returns an empty one if not found
                * @param key name of the prefab
                *
                * @return Prefab's configuration
                * 
                * @warning This function should not necessarily be used as the engine already uses it in it's
                * regular methods. for any prefab call, refer to script's methods or ECSManager's methods
                *
                */
                const nlohmann::json& getPrefab(const std::string& key) const;
                void loadPrefab(const std::string& filePath, const std::string& prefabName);

            private:
                std::unordered_map<std::string, nlohmann::json> _prefabs;
        };
    }

#endif
