#ifndef ECS_JSON_COMPONENT_FACTORY_HPP_
    #define ECS_JSON_COMPONENT_FACTORY_HPP_

    #include <functional>
    #include <unordered_map>
    #include "json.hpp"
    #include "Entity.hpp"
    #include "Component/Components.hpp"

    namespace ECS
    {

        //Forward Declaration
        class ECSManager;

        class JsonToComponentFactory {
            public:
                JsonToComponentFactory(ECS::ECSManager* ecsManager);

                void setComponentFromJson(ECS::entity_id id, std::string compName, nlohmann::json compData);

            private:
                ECS::ECSManager* _ecsManager;
                std::unordered_map<std::string, std::function<void(nlohmann::json, ECS::entity_id)>> _jsonToComp;

                template <typename T>
                T getJsonValue(const nlohmann::json& j, const std::string& key) {
                    if (j.contains(key)) {
                        return j[key].get<T>();
                    } else {
                        return T();
                    }
                }
        };

    }

#endif