/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "Mario.hpp"

extern "C" ECS::Mario *createScript()
{
    return new ECS::Mario();
}

void ECS::Mario::onStart()
{
    _pos = Game->getComponent<ECS::Component::Position>(_selfID);
    _vel = Game->getComponent<ECS::Component::Velocity>(_selfID);
    _draw = Game->getComponent<ECS::Component::Drawable>(_selfID);
    _acc = Game->getComponent<ECS::Component::Acceleration>(_selfID);
    _rigidbody = Game->getComponent<ECS::Component::RigidBody>(_selfID);

    if (!_pos || !_vel || !_draw || !_acc || !_rigidbody) {
        return;
    }

    ECS::Vector2Df camPos = {_pos->vect.x, Game->getWindow()->getCamera()->getPosition().y};
    Game->getWindow()->getCamera()->setPosition(camPos);

    int volume = Game->getGlobalVariable<unsigned int>("bgm_volume");
    Game->getAudio("game_music")->setVolume(volume);
    Game->getAudio("game_music")->play();
    Game->getAudio("game_music")->setLoop(true);
}

void ECS::Mario::onUpdate()
{
    if (!_pos || !_vel || !_draw || !_acc || !_rigidbody) {
        return;
    }
    if (Game->getWindow()->isKeyJustPressed(ECS::Key::Space)) {
        this->_coyoteTimeDelay = 0.15f;
    }
    this->_coyoteTimeDelay -= Game->getDeltaTime();
    this->_actions[Actions::Jump] = this->_coyoteTimeDelay > 0;
    this->_actions[Actions::Left] = Game->getWindow()->isKeyPressed(ECS::Key::Left);
    this->_actions[Actions::Right] = Game->getWindow()->isKeyPressed(ECS::Key::Right);
    this->_actions[Actions::Run] = Game->getWindow()->isKeyPressed(ECS::Key::LShift);
    if (Game->getWindow()->isKeyJustPressed(ECS::Key::Escape)) {
        Game->getAudio("game_music")->stop();
        Game->loadWorld("menu");
    }
    if (!this->_isDead && !this->_isVictory) {
        this->movement();
        if (this->_pos->vect.y > 850) {
            this->die();
        }
    } else {
        this->_deathCooldown -= Game->getDeltaTime();
        if (this->_deathCooldown < 0) {
            if (this->_isDead) {
                Game->loadWorld("menu");
            } else if (this->_isVictory) {
                this->playSound("win");
                Game->loadWorld("victory");
            }
        }
    }
    this->cameraFollow();
    this->chooseAnimation();
}

void ECS::Mario::onCollision(ECS::entity_id id)
{
    auto e = Game->getComponent<ECS::Component::Tag>(id);
    auto ePos = Game->getComponent<ECS::Component::Position>(id);
    if (e != nullptr) {
        if (e->value == "collectable") {
            this->playSound("collect");
            if (!Game->getGlobalVariable<bool>("visual_sensitivity")) {
                this->spawnPrefabAt("coin_got", ePos->vect.x, ePos->vect.y);
            }
            Game->destroyEntity(id);
            return;
        }
        if (e->value == "flag" && !this->_isVictory) {
            this->playSound("flagpole");
            Game->getAudio("game_music")->stop();
            this->_vel->vect.x = 0;
            this->_vel->vect.y = -300;
            this->_acc->vect *= 0;
            this->_deathCooldown = 2;
            this->_isVictory = true;
            Game->removeComponent<ECS::Component::RigidBody>(_selfID);
            return;
        }
        if (e->value == "ennemy") {
            if (ePos->vect.y - this->_pos->vect.y > 42) {
                this->_vel->vect.y = -100;
                this->playSound("stomp");
                auto eScript = Game->getComponent<ECS::Component::Script>(id);
                if (eScript) {
                    eScript->content->onEvent("crushed");
                }
            } else {
                this->die();
            }
        }
    }
}

void ECS::Mario::chooseAnimation()
{
    std::string nextSprite = "mario_idle";
    if (_vel->vect.x != 0) {
        nextSprite = "mario_walk";
    }
    if (_vel->vect.y != 0) {
        nextSprite = "mario_jump";
    }
    if (this->_isDead) {
        nextSprite = "mario_dead";
    }
    if (_currentSpriteName != nextSprite) {
        _currentSpriteName = nextSprite;
        this->_draw->sprite = Game->getSprite(nextSprite);
    }
    if (this->_prevVelocityX != _vel->vect.x && this->_vel->vect.x != 0) {
        this->_prevVelocityX = _vel->vect.x;
    }
    _draw->sprite->setScale(ECS::Vector2Df{this->_prevVelocityX < 0.0f ? -1.0f : 1.0f, 1});
}

void ECS::Mario::movement()
{
    _rigidbody->gravityScale = this->_vel->vect.y < -200 ? 100 : 150;
    int speed = 600;
    _acc->vect.x = this->_actions[Actions::Left] ? -speed : (this->_actions[Actions::Right] ? speed : 0);

    if (_acc->vect.x == 0) {
        // Gradually reduce velocity towards zero (damping)
        if (_vel->vect.x > 0) {
            _vel->vect.x = std::max(0.0f, _vel->vect.x - 10.0f); // Decrease velocity (smooth stop)
        }
        else if (_vel->vect.x < 0) {
            _vel->vect.x = std::min(0.0f, _vel->vect.x + 10.0f); // Increase velocity towards 0 (smooth stop)
        }
    }
    _vel->vect.x = std::clamp(_vel->vect.x, -300.0f, 300.0f);

    if (this->_actions[Actions::Jump] && _vel->vect.y == 0) {
        this->playSound("jump");
        _vel->vect.y = -650;
    }
}

void ECS::Mario::applyCameraShake()
{
    if (this->_shakeIntensity > 0.0f) {
        // Apply random shake offset on the X-axis based on the intensity
        float shakeX = (rand() % 200 - 100) * (this->_shakeIntensity / 100.0f);  // Random shake in X

        // Create the shake offset as a Vector2f (shake only on X-axis)
        ECS::Vector2Df shakeOffset = {shakeX, 0.0f};

        // Move the camera by the shake offset (only on X-axis)
        Game->getWindow()->getCamera()->move(shakeOffset);

        // Gradually reduce shake intensity
        this->_shakeIntensity -= 1.0f;  // Decrease shake intensity over time
        if (this->_shakeIntensity < 0.0f) {
            this->_shakeIntensity = 0.0f;  // Stop the shaking when intensity reaches 0
        }
    }
}

void ECS::Mario::cameraFollow()
{
    // Get the smooth target position for the camera (X and Y)
    ECS::Vector2Df camPos = {_pos->vect.x, Game->getWindow()->getCamera()->getPosition().y};
    if (Game->getGlobalVariable<bool>("motion_sickness")) {
        Game->getWindow()->getCamera()->setPosition(camPos);
        return;
    }
    ECS::Vector2Df currentCamPos = Game->getWindow()->getCamera()->getPosition();

    // Calculate the offset for the camera based on the player's velocity (leading the camera in the direction of movement)
    float leadFactor = 0.5f;  // Controls how much the camera leads the player; adjust for responsiveness
    float offsetX = _vel->vect.x * leadFactor;  // Offset camera to show more of the front

    // Smooth the vertical position of the camera
    float verticalLerpSpeed = 0.2f;  // Controls how fast the camera adjusts to vertical movement
    ECS::Vector2Df smoothCamPos = {
        currentCamPos.x + (camPos.x + offsetX - currentCamPos.x) * 0.1f,  // X-axis smoothing with leading effect
        currentCamPos.y + (camPos.y - currentCamPos.y) * verticalLerpSpeed  // Y-axis smoothing
    };

    // Create a Vector2f for the smooth movement (difference between target and current position)
    ECS::Vector2Df moveOffset = {smoothCamPos.x - currentCamPos.x, smoothCamPos.y - currentCamPos.y};

    // Move the camera smoothly to the target position
    if (!this->_isDead)
        Game->getWindow()->getCamera()->move(moveOffset);

    // Apply camera shake after setting the smooth position
    applyCameraShake();
}

void ECS::Mario::playSound(std::string name)
{
    int volume = Game->getGlobalVariable<unsigned int>("sfx_volume");
    auto snd = Game->getAudio(name);
    snd->setVolume(volume);
    snd->setSpamable(true);
    snd->play();
}

void ECS::Mario::die()
{
    this->_vel->vect = {0, -400};
    this->_acc->vect = {0, 0};
    this->_shakeIntensity = 10;
    this->playSound("die");
    Game->getAudio("game_music")->stop();
    this->_isDead = true;
    Game->removeComponent<ECS::Component::Hitbox>(_selfID);
}
