/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef ECSMANAGER_HPP_
    #define ECSMANAGER_HPP_

    #include <memory>
    #include <unordered_map>
    #include <string>
    #include <vector>
    #include <thread>

    #include "Interfaces/IWindow.hpp"

    #include "Managers/Registry.hpp"
    #include "Managers/SystemManager.hpp"
    #include "Managers/GlobalDataManager.hpp"
    #include "Assets/AudioManager.hpp"
    #include "Assets/PrefabManager.hpp"
    #include "Assets/ScriptManager.hpp"
    #include "Assets/SpriteManager.hpp"

namespace ECS {

    //Forward Declaration
    class JsonToComponentFactory;

    /**
    * This class manages the entire engine.
    * This is the class that is passed to scripts to be able to modify the game at will.
    * It is also the one managing and executing the registry (component and entity manager) as well as the systems
    * It is also responsible for json parsing as well as world management.
    *
    */
    class ECSManager {

        public:
            /**
            * Create the engine's class that manages all the worlds and systems.
            * @param name Name of the game you create (the name of the window)
            * @param isGraphic Enables the window and graphic systems (Drawable, animate, parallax, etc)
            * @param isLogic Enables the logic systems (collisions, scripts, etc)
            * @param preparedWindow shared_ptr to a window you setup that overrides the default one. It is not necessary
            *
            */
            ECSManager(const std::string &name = "Game", const std::string &assetPath = "./assets");
            ~ECSManager();

            /**
            * Create an empty world with a name
            * @param path Name of the world to create
            *
            */
            void createWorld(const std::string& worldName);

            /**
            * Changes the currently active world
            * @param worldName name of the world
            *
            */
            void changeWorld(const std::string& worldName);

            /**
            * Load a world from a configuration file
            * @param path Path of the world's configuration file
            *
            */
            void loadWorld(const std::string& filePath);

            /**
            * Runs all of the systems at once
            *
            */
            void runSystems();

            /**
            * Returns the current world's registry
            * @return Current registry of the world
            *
            */
            Registry& getCurrentRegistry();

            /**
            * Create an empty entity in the current world
            *
            * @return ID of the created entity
            */
            const ECS::entity_id &createEntity();

            /**
            * Create an entity from a prefab in the AssetStorage singleton
            * @param prefabName name of the prefab
            * 
            * @return ID of the created entity
            *
            */
            ECS::entity_id createEntityFromPrefab(const std::string& prefabName);

            /**
            * Destroy an entity in the current world
            * @param id Entity ID to destroy
            *
            */
            void destroyEntity(const entity_id &id);

            /**
            * Returns the used window's pointer wrapped in a shared::ptr
            *
            * @return Shared pointer of the IWindow
            */
            std::shared_ptr<IWindow> getWindow();

            void setWindow(std::shared_ptr<IWindow> newWindow);

            /**
            * Returns elaped time this frame in seconds
            * @return Elapsed time
            *
            */
            const double &getDeltaTime();


            /**
            * Adds a system to the system manager
            * @tparam System Struct of the system
            * @tparam Args Arguments required by the system at initialisation (usually the window)
            *
            */
            template <typename System, typename... Args>
            void addSystem(Args&&... args)
            {
                this->_systemManager->addSystem<System>(std::forward<Args>(args)...);
            }

            /**
            * Add a component to an entity in the current world
            * @param id Entity ID
            * @tparam Component Component's struct which's values are setup or not
            *
            */
            template <typename Component>
            void addComponent(entity_id id, Component comp)
            {
                this->getCurrentRegistry().addComponent(id, comp);
            }

            /**
            * Remove a component from an entity in the current world
            * @param id Entity ID
            * @tparam Component Component's struct
            * 
            * @warning It should be called like this: removeComponent<ComponentStructType>(id)
            *
            */
            template <typename Component>
            void removeComponent(entity_id id)
            {
                this->getCurrentRegistry().removeComponent<Component>(id);
            }

            /**
            * Get a component from an entity in the current world, you can then modify the shared_ptr component
            * to directly modify it's information inside the entity, no need to re-add it
            * @param id Entity ID
            * @tparam Component Component's struct
            *
            * @warning It should be called like this: getComponent<ComponentStructType>(id)
            *
            * @return Entity's component wrapped in a shared_ptr
            *
            */
            template <typename Component>
            std::shared_ptr<Component> getComponent(entity_id id)
            {
                return this->getCurrentRegistry().getComponent<Component>(id);
            }

            /**
            * Returns a list of all the entities that have a component type, usefull when you create a System
            * or want to know only certain entities to increase performance
            * @tparam Component Component's struct
            * 
            * @warning It should be called like this: getEntitiesWithComponent<ComponentStructType>()
            *
            */
            template <typename Component>
            std::vector<entity_id> getEntitiesWithComponent()
            {
                return this->getCurrentRegistry().getEntitiesWithComponent<Component>();
            }

            /**
             * Updates the engine's systems, events and deltaTime
             */
            void update();

            /**
            * call an event for the server to interprete
            * @param event Event name or information
            *
            */
            void callEvent(std::string event)
            {
                this->_events.push_back(event);
            }

            /**
            * returns all the events that happened this frame
            * @return list of all the events that happened thsi frame
            *
            */
            std::vector<std::string> getAllEventsThisFrame()
            {
                return this->_events;
            }

            /**
            * get a sprite from the sprite manager
            * @param name name of the sprite
            *
            */
            std::shared_ptr<ECS::IDrawable> getSprite(std::string name)
            {
                return this->_spriteManager->getSprite(name)->clone();
            }

            /**
            * get a script from the script manager
            * @param name name of the script
            *
            */
            std::shared_ptr<ECS::IScript> getScript(std::string name)
            {
                return this->_scriptManager->getScript(name);
            }

            /**
            * get a audio from the audio manager
            * @param name name of the audio
            *
            */
            std::shared_ptr<ECS::IAudio> getAudio(std::string name)
            {
                return this->_audioManager->getAudio(name);
            }

            /**
            * Sets a variable of any type at an index in the GlobalDataManager
            * @tparam Variable type
            *
            * @warning It should be called like this: set<VariableType>(index, value)
            *
            */
            template <typename T>
            void setGlobalVariable(const std::string &index, const T& value)
            {
                this->_globalData->set(index, value);
            }

            /**
            * Returns a variable of any type at an index from the GlobalDataManager
            * @tparam Variable type
            *
            * @warning It should be called like this: getGlobalVariable<VariableType>(index)
            *
            * @return Variable of type VariableType
            *
            */
            template <typename T>
            T getGlobalVariable(const std::string &index)
            {
                return this->_globalData->get<T>(index);
            }

        private:
            std::string _assetPath;
            std::shared_ptr<ECS::IWindow> _window;
            double _dt;

            std::unordered_map<std::string, std::shared_ptr<Registry>> worlds;
            std::unique_ptr<SystemManager> _systemManager;
            std::shared_ptr<Registry> _currentRegistry;

            std::unique_ptr<ECS::GlobalDataManager> _globalData;

            std::unique_ptr<ECS::JsonToComponentFactory> _jsonToCompFactory;

            std::unique_ptr<AudioManager> _audioManager;
            std::unique_ptr<PrefabManager> _prefabManager;
            std::unique_ptr<ScriptManager> _scriptManager;
            std::unique_ptr<SpriteManager> _spriteManager;

            std::vector<std::string> _events;

            void loadEntitiesFromJson(const nlohmann::json& worldData);
            ECS::entity_id instantiatePrefab(const std::string& prefabName, const nlohmann::json& overrideData);
        };

    }

#endif
