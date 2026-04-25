/*
** EPITECH PROJECT, 2024
** RType
** File description:
** SystemManager Class
*/

#ifndef SYSTEM_MANAGER_HPP_
    #define SYSTEM_MANAGER_HPP_

    #include <memory>
    #include <functional>
    #include <chrono>
    #include <cmath>

    #include "Interfaces/ISystem.hpp"
    #include "Assets/SystemPluginManager.hpp"

    namespace ECS
    {
        /**
        * Responsible for running and adding systems that are active during the execution
        * It also keeps track of the deltaTime between frames
        *
        */
        class SystemManager {

            public:
                SystemManager(std::shared_ptr<ECS::IWindow>& winPtr);
                ~SystemManager();

                template <typename System, typename... Args>
                void addSystem(Args&&... args)
                {
                    this->_systems.push_back(std::make_unique<System>(std::forward<Args>(args)...));
                }

                void runAllSystems(ECS::Registry &R);
                double getDeltaTime();


            private:
                std::unique_ptr<ECS::SystemPluginManager> _systemPluginManager;
                std::vector<std::shared_ptr<ECS::ISystem>> _systems;
                std::chrono::steady_clock::time_point _lastTime;
                std::shared_ptr<ECS::IWindow> _winPtr;
                double _dt = 0;

        };
    }

#endif