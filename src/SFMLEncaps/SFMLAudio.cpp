/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#include "SFMLAudio.hpp"

ECS::SFMLAudio::SFMLAudio()
    : _volume(100.0f), _loop(false), _spamable(false)
{
}

ECS::SFMLAudio::~SFMLAudio()
{
}

bool ECS::SFMLAudio::loadFromFile(std::string filepath)
{
    if (!_buffer.loadFromFile(filepath)) {
        return false;
    }
    this->_sound.setBuffer(_buffer);
    this->_sound.setVolume(_volume);
    this->_sound.setLoop(_loop);
    return true;
}

void ECS::SFMLAudio::setVolume(const float &volume)
{
    this->_volume = volume;
    this->_sound.setVolume(volume);
}

const float &ECS::SFMLAudio::getVolume()
{
    return this->_volume;
}

void ECS::SFMLAudio::setLoop(bool loop)
{
    this->_loop = loop;
    this->_sound.setLoop(_loop);
}

void ECS::SFMLAudio::setSpamable(bool spam)
{
    this->_spamable = spam;
}

void ECS::SFMLAudio::play()
{
    if (this->_spamable || this->_sound.getStatus() != sf::Sound::Playing) {
        this->_sound.play();
    }
}

void ECS::SFMLAudio::stop()
{
    this->_sound.stop();
}
