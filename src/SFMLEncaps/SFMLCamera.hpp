/*
** EPITECH PROJECT, 2024
** Rtype
** File description:
** ErrorException
*/

#ifndef ECS_SFML_CAMERA_H
    #define ECS_SFML_CAMERA_H

    #include "Interfaces/ICamera.hpp"
    #include <SFML/Graphics.hpp>

    namespace ECS {

        class SFMLCamera : public ICamera {
        public:
            SFMLCamera() : _zoom(1.0f), _rotation(0.0f) {
                _view.setCenter(0, 0);  // Default position at (0, 0)
                _view.setSize(800, 600); // Default size
            }

            void setPosition(const ECS::Vector2Df &pos) override {
                this->_pos = pos;
                _view.setCenter(pos.x, pos.y);
                sf::FloatRect rect = _view.getViewport();

                sf::Vector2f viewCenter = _view.getCenter();
                sf::Vector2f viewSize = _view.getSize();

                float left = viewCenter.x - viewSize.x / 2.0f;
                float top = viewCenter.y - viewSize.y / 2.0f;
                float right = left + viewSize.x;
                float bottom = top + viewSize.y;

                this->_bounds.x = left;
                this->_bounds.y = top;
                this->_bounds.w = right - left;
                this->_bounds.h = bottom - top;
            }

            const ECS::Vector2Df &getPosition() override {
                return this->_pos;
            }

            const ECS::Rect2Df &getBounds() override {
                return this->_bounds;
            }

            void setSize(const ECS::Vector2Du &size) override {
                this->_size = size;
                _view.setSize(size.x, size.y);
            }

            const ECS::Vector2Du &getSize() override {
                return this->_size;
            }

            void setZoom(float zoomLevel) override {
                _zoom = zoomLevel;
                _view.setSize(_view.getSize().x * _zoom, _view.getSize().y * _zoom);
            }

            float getZoom() const override {
                return _zoom;
            }

            void setRotation(float angle) override {
                _rotation = angle;
                _view.setRotation(_rotation);
            }

            float getRotation() const override {
                return _rotation;
            }

            void apply() const override {
                // In SFML, the view needs to be applied to the window during drawing.
            }

            void move(const ECS::Vector2Df &movement) {
                this->_pos += movement;
                this->setPosition(this->_pos);
            }

            const sf::View& getView() const {
                return _view;
            }

        private:
            sf::View _view;
            ECS::Vector2Df _pos;
            ECS::Vector2Du _size;
            ECS::Rect2Df _bounds;
            float _zoom;
            float _rotation;
        };

    } // namespace ECS

#endif // ECS_SFML_CAMERA_H

