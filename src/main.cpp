/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** main
*/

#include "Headers.hpp"
#include "ECSManager.hpp"
#include "SFMLEncaps/SFMLWindow.hpp"
#include <random>

// ECS::AssetStorage& ASSET_STORAGE = ECS::AssetStorage::getInstance();

int main(int argc, char* argv[])
{
    try {
        //PROGRAM START
        ECS::ECSManager M("RType", "./assets");
        M.setGlobalVariable<unsigned int>("bgm_volume", 100);
        M.setGlobalVariable<unsigned int>("sfx_volume", 100);
        M.loadWorld("menu");

        while (M.getWindow()->isOpen()) {
            M.getWindow()->clear();
            M.update();
            M.getWindow()->display();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    return 0;
}
