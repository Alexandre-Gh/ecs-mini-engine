/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef SPRITE_MANAGER_HPP_
    #define SPRITE_MANAGER_HPP_

    #include <filesystem>
    #include <memory>
    #include <unordered_map>
    #include <fstream>
    #include <iostream>
    #include <functional>

    #include "Component/Components.hpp"
    #include "Interfaces/IDrawable.hpp"
    #include "SFMLEncaps/SFMLDrawable.hpp"

    namespace ECS
    {
        /**
        * This class loads the sprites from the asset directory
        * All of the ressource's key names correspond to the name of their files in the asset directory.
        *
        * The asset directory's structure cannot be modified
        *
        */
        class SpriteManager {
            public:

                SpriteManager(std::string path);
                ~SpriteManager();

                /**
                * Returns a sprite, returns an empty one if not found
                * @param key name of the sprite
                *
                * @return Sprite
                *
                */
                std::shared_ptr<ECS::IDrawable> getSprite(const std::string& key);

            private:
                std::unordered_map<std::string, std::shared_ptr<ECS::IDrawable>> _sprites;
                std::shared_ptr<ECS::IDrawable> _defaultSprite;
        };
    }

#endif
