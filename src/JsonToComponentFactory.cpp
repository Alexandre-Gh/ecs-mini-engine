#include "JsonToComponentFactory.hpp"
#include "ECSManager.hpp"

ECS::JsonToComponentFactory::JsonToComponentFactory(ECS::ECSManager *ecsManager) :
     _ecsManager(ecsManager)
{
            // Setup the this->_jsonToComp mapping
            this->_jsonToComp["Position"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Position comp;
                comp.vect.x = this->getJsonValue<int>(j, "x");
                comp.vect.y = this->getJsonValue<int>(j, "y");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Velocity"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Velocity comp;
                comp.vect.x = this->getJsonValue<int>(j, "x");
                comp.vect.y = this->getJsonValue<int>(j, "y");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Acceleration"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Acceleration comp;
                comp.vect.x = this->getJsonValue<int>(j, "x");
                comp.vect.y = this->getJsonValue<int>(j, "y");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Hitbox"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Hitbox comp;
                comp.bounds.x = this->getJsonValue<int>(j, "x");
                comp.bounds.y = this->getJsonValue<int>(j, "y");
                comp.bounds.w = this->getJsonValue<int>(j, "w");
                comp.bounds.h = this->getJsonValue<int>(j, "h");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["State"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::State comp;
                comp.value = this->getJsonValue<std::string>(j, "value");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Tag"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Tag comp;
                comp.value = this->getJsonValue<std::string>(j, "value");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Script"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Script comp;
                comp.content = _ecsManager->getScript(this->getJsonValue<std::string>(j, "name"));
                if (comp.content == nullptr) {
                    return;
                }
                if (!comp.content->setEcsManager(_ecsManager)) {
                    return;
                }
                comp.content->setEntityID(id);
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Drawable"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Drawable comp;
                comp.sprite = _ecsManager->getSprite(this->getJsonValue<std::string>(j, "sprite"));
                if (comp.sprite == nullptr) {
                    return;
                }
                comp.center = this->getJsonValue<bool>(j, "center");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Animation"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Animation comp;
                comp.rect.x = 0;
                comp.rect.y = 0;
                comp.rect.w = this->getJsonValue<int>(j, "w");
                comp.rect.h = this->getJsonValue<int>(j, "h");
                comp.fps = this->getJsonValue<int>(j, "fps");
                comp.destroyAtEnd = this->getJsonValue<bool>(j, "destroy");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Parallax"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Parallax comp;
                comp.speed = this->getJsonValue<int>(j, "speed");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["Health"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::Health comp;
                comp.health = this->getJsonValue<int>(j, "health");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["RigidBody"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::RigidBody comp;
                comp.gravityScale = this->getJsonValue<int>(j, "gravityScale");
                comp.mass = this->getJsonValue<int>(j, "mass");
                comp.bounce = this->getJsonValue<int>(j, "bounce");
                _ecsManager->addComponent(id, comp);
            };

            this->_jsonToComp["DrawableText"] = [this](nlohmann::json j, ECS::entity_id id) {
                ECS::Component::DrawableText comp;
                comp.text = this->getJsonValue<std::string>(j, "text");
                comp.size = this->getJsonValue<unsigned int>(j, "size");
                comp.center = this->getJsonValue<bool>(j, "center");
                _ecsManager->addComponent(id, comp);
            };
}

void ECS::JsonToComponentFactory::setComponentFromJson(ECS::entity_id id, std::string compName, nlohmann::json compData)
{
    if (this->_jsonToComp.count(compName) != 0) {
        this->_jsonToComp[compName](compData, id);
    }
}
