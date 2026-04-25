/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#include "SFMLWindow.hpp"

ECS::SFMLWindow::SFMLWindow(const std::string& title, ECS::Vector2Du size)
{
    this->_camera = std::make_shared<ECS::SFMLCamera>();
    this->_text = std::make_shared<ECS::SFMLDrawableText>();
    std::filesystem::path base_path = std::filesystem::current_path();
    std::filesystem::path font_path = base_path / "../" / "../" / "../" / "ecs" / "assets" / "Monocraft.ttf";
    if (!this->_text->setFont(font_path.string())) {
        this->_text->setFont("./assets/Monocraft.ttf");
    }

    this->open(title, size);
}

ECS::SFMLWindow::~SFMLWindow()
{
    this->_window.close();
}

bool ECS::SFMLWindow::open(const std::string& title, ECS::Vector2Du size)
{
    _window.create(sf::VideoMode(size.x, size.y), title);
    this->_window.setFramerateLimit(60);
    ECS::Vector2Df cameraPos(size.x / 2, size.y / 2);

    this->_camera->setPosition(cameraPos);
    this->_camera->setSize(size);
    this->setSize(size);
    return _window.isOpen();
}

void ECS::SFMLWindow::close()
{
    _window.close();
}

void ECS::SFMLWindow::clear()
{
    _window.clear();
    this->_lastKeyPressed = this->_keyPressed;
    this->_leftMouse = MouseButton();
    this->_rightMouse = MouseButton();
    this->_leftMouse.hold = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    this->_rightMouse.hold = sf::Mouse::isButtonPressed(sf::Mouse::Button::Right);
    while (this->_window.pollEvent(this->_event)) {
        switch (this->_event.type) {
            case sf::Event::Closed: this->close(); break;
            case sf::Event::KeyPressed:
                this->_keyPressed[this->_event.key.code] = true;
                break;
            case sf::Event::KeyReleased:
                this->_keyPressed[this->_event.key.code] = false;
                break;
            case sf::Event::MouseButtonReleased:
                this->_leftMouse.released = (this->_event.mouseButton.button == sf::Mouse::Left);
                this->_rightMouse.released = (this->_event.mouseButton.button == sf::Mouse::Right);
                break;
            case sf::Event::MouseButtonPressed:
                this->_leftMouse.pressed = (this->_event.mouseButton.button == sf::Mouse::Left);
                this->_rightMouse.pressed = (this->_event.mouseButton.button == sf::Mouse::Right);
                break;
        }
    }
}

void ECS::SFMLWindow::draw(ECS::IDrawable &drawable)
{
    ECS::SFMLDrawable &sfmlDrawable = static_cast<ECS::SFMLDrawable&>(drawable);
    this->_window.draw(sfmlDrawable.getSFMLSprite());
}

void ECS::SFMLWindow::drawText(std::string text, unsigned int size, ECS::Vector2Df pos)
{
    this->_text->setCharacterSize(size);
    this->_text->setText(text);
    this->_text->setPosition(pos);
    ECS::SFMLDrawableText &sfmlDrawable = static_cast<ECS::SFMLDrawableText&>(*this->_text);
    this->_window.draw(sfmlDrawable.getSFMLText());
}

void ECS::SFMLWindow::display()
{
    this->_window.setView(std::static_pointer_cast<SFMLCamera>(this->_camera)->getView());
    _window.display();
}

bool ECS::SFMLWindow::isOpen()
{
    return _window.isOpen();
}

const ECS::Vector2Du& ECS::SFMLWindow::getSize()
{
    return this->_size;
}

void ECS::SFMLWindow::setSize(const ECS::Vector2Du& size)
{
    this->_size = size;
    sf::Vector2u newSize(size.x, size.y);
    this->_window.setSize(newSize);
}

void ECS::SFMLWindow::setFramerate(unsigned int fps)
{
    this->_window.setFramerateLimit(fps);
}

void ECS::SFMLWindow::setCamera(std::shared_ptr<ICamera> camera)
{
    this->_camera = camera;
    // _window.setView(static_cast<SFMLCamera*>(_camera)->getView());
}

std::shared_ptr<ECS::ICamera> ECS::SFMLWindow::getCamera()
{
    return _camera;
}

bool ECS::SFMLWindow::isKeyPressed(ECS::Key key)
{
    auto it = this->_keyPressed.find(static_cast<sf::Keyboard::Key>(key));
    if (it != this->_keyPressed.end()) {
        return it->second; // the value associated with the key
    } else {
        // Handle the case where the key is not found
        return false; // or some other default value/error handling
    }
}

bool ECS::SFMLWindow::isKeyJustPressed(ECS::Key key)
{
    sf::Keyboard::Key actualKey = static_cast<sf::Keyboard::Key>(key);
    return this->_keyPressed[actualKey] == true && this->_lastKeyPressed[actualKey] == false;
}

bool ECS::SFMLWindow::isLeftMousePressed()
{
    return this->_leftMouse.hold;
}

bool ECS::SFMLWindow::isLeftMouseJustReleased()
{
    return this->_leftMouse.released;
}

bool ECS::SFMLWindow::isLeftMouseJustPressed()
{
    return this->_leftMouse.pressed;
}

bool ECS::SFMLWindow::isRightMousePressed()
{
    return this->_rightMouse.hold;
}

bool ECS::SFMLWindow::isRightMouseJustReleased()
{
    return this->_rightMouse.released;
}

bool ECS::SFMLWindow::isRightMouseJustPressed()
{
    return this->_rightMouse.pressed;
}

const ECS::Vector2Di& ECS::SFMLWindow::getMousePosition()
{
    this->_mousePosition.x = this->_window.mapPixelToCoords(sf::Mouse::getPosition(this->_window)).x;
    this->_mousePosition.y = this->_window.mapPixelToCoords(sf::Mouse::getPosition(this->_window)).y;
    return this->_mousePosition;
}

const ECS::Vector2Di& ECS::SFMLWindow::getMouseTranslation()
{
    return this->_mouseTranslation;
}
