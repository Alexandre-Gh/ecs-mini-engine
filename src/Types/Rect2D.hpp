/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef RECT2D_HPP_
    #define RECT2D_HPP_

    #include <iostream>

    namespace ECS {

        /**
        * This class defines a standardisation for rect in the game engine.
        * The abstractions of the interfaces have to adapt their values to it
        * 
        * @tparam type of the stored values
        *
        */
        template <typename T>
        class Rect2D {
            public:
                T x, y, w, h;

                Rect2D() : x(0), y(0), w(0), h(0) {}

                Rect2D(T x, T y, T w, T h) : x(x), y(y), w(w), h(h) {}

                Rect2D(const Rect2D& other) : x(other.x), y(other.y), w(other.w), h(other.h) {}

                Rect2D& operator=(const Rect2D& other) {
                    x = other.x;
                    y = other.y;
                    w = other.w;
                    h = other.h;
                    return *this;
                }

                Rect2D operator+(const Rect2D& other) const {
                    return Rect2D(x + other.x, y + other.y, w + other.w, h + other.h);
                }

                Rect2D operator-(const Rect2D& other) const {
                    return Rect2D(x - other.x, y - other.y, w - other.w, h - other.h);
                }

                Rect2D operator*(T scalar) const {
                    return Rect2D(x * scalar, y * scalar, w * scalar, h * scalar);
                }

                Rect2D operator/(T scalar) const {
                    if (scalar == 0) {
                        throw std::invalid_argument("Division by zero!");
                    }
                    return Rect2D(x / scalar, y / scalar, w / scalar, h / scalar);
                }

                Rect2D& operator+=(const Rect2D& other) {
                    x += other.x;
                    y += other.y;
                    w += other.w;
                    h += other.h;
                    return *this;
                }

                Rect2D& operator-=(const Rect2D& other) {
                    x -= other.x;
                    y -= other.y;
                    w -= other.w;
                    h -= other.h;
                    return *this;
                }

                Rect2D& operator*=(T scalar) {
                    x *= scalar;
                    y *= scalar;
                    w *= scalar;
                    h *= scalar;
                    return *this;
                }

                Rect2D& operator/=(T scalar) {
                    if (scalar == 0) {
                        throw std::invalid_argument("Division by zero!");
                    }
                    x /= scalar;
                    y /= scalar;
                    w /= scalar;
                    h /= scalar;
                    return *this;
                }

                bool operator==(const Rect2D& other) const {
                    return x == other.x && y == other.y && w == other.w && h == other.h;
                }

                bool operator!=(const Rect2D& other) const {
                    return !(*this == other);
                }

                /**
                * Checks if a point is inside the rect
                * @param px X position
                * @param py Y position
                *
                * @return True if there is a collision
                *
                */
                bool contains(T px, T py) const {
                    return px >= x && px <= x + w && py >= y && py <= y + h;
                }

                /**
                * Checks if a rect intersects with another rect
                * @param other rect to check the intersection
                *
                * @return True if there is an intersection
                *
                */
                bool intersects(const Rect2D& other) const {
                    return !(x + w <= other.x || x >= other.x + other.w || y + h <= other.y || y >= other.y + other.h);
                }

                friend std::ostream& operator<<(std::ostream& os, const Rect2D& rect) {
                    os << "(" << rect.x << ", " << rect.y << ", " << rect.w << ", " << rect.h << ")";
                    return os;
                }
        };

        typedef Rect2D<int>          Rect2Di;
        typedef Rect2D<float>          Rect2Df;

    }

#endif
