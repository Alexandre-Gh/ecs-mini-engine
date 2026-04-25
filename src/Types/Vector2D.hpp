/*
** EPITECH PROJECT, 2024
** RType
** File description:
** EntityManager Class
*/

#ifndef VECTOR2D_HPP_
    #define VECTOR2D_HPP_

    #include <iostream>
    #include <cmath>

    namespace ECS {

        /**
        * This class defines a standardisation for vectors in the game engine.
        * The abstractions of the interfaces have to adapt their values to it
        *
        */
        template <typename T>
        class Vector2D {
            public:
                T x, y;

                Vector2D() : x(0), y(0) {}
                Vector2D(T x, T y) : x(x), y(y) {}
                Vector2D(const Vector2D& other) : x(other.x), y(other.y) {}

                // Assignment operator
                Vector2D& operator=(const Vector2D& other) {
                    x = other.x;
                    y = other.y;
                    return *this; // Return the current object for chained assignment
                }

                Vector2D operator+(const Vector2D& other) const {
                    return Vector2D(x + other.x, y + other.y);
                }

                Vector2D operator-(const Vector2D& other) const {
                    return Vector2D(x - other.x, y - other.y);
                }

                Vector2D operator*(T scalar) const {
                    return Vector2D(x * scalar, y * scalar);
                }

                Vector2D operator/(T scalar) const {
                    if (scalar == 0) {
                        throw std::invalid_argument("Division by zero!");
                    }
                    return Vector2D(x / scalar, y / scalar);
                }

                bool operator==(const Vector2D& other) const {
                    return x == other.x && y == other.y;
                }

                bool operator!=(const Vector2D& other) const {
                    return !(*this == other);
                }

                Vector2D& operator+=(const Vector2D& other) {
                    x += other.x;
                    y += other.y;
                    return *this;
                }

                Vector2D& operator-=(const Vector2D& other) {
                    x -= other.x;
                    y -= other.y;
                    return *this;
                }

                Vector2D& operator*=(T scalar) {
                    x *= scalar;
                    y *= scalar;
                    return *this;
                }

                Vector2D& operator/=(T scalar) {
                    if (scalar == 0) {
                        throw std::invalid_argument("Division by zero!");
                    }
                    x /= scalar;
                    y /= scalar;
                    return *this;
                }

                /**
                * Computes the dot of two vectors
                * @param other vector to compute with
                *
                * @return The computed vector
                *
                */
                T dot(const Vector2D& other) const {
                    return x * other.x + y * other.y;
                }

                /**
                * Computes the magnitude of two vectors
                * @param other vector to compute with
                *
                * @return The computed vector
                *
                */
                T magnitude() const {
                    return std::sqrt(x * x + y * y);
                }

                /**
                * Returns the normalised vector
                *
                * @return The normalised vector
                *
                */
                Vector2D normalize() const {
                    T mag = magnitude();
                    if (mag == 0) {
                        throw std::invalid_argument("Cannot normalize a zero vector!");
                    }
                    return *this / mag;
                }

                friend std::ostream& operator<<(std::ostream& os, const Vector2D& vec) {
                    os << "(" << vec.x << ", " << vec.y << ")";
                    return os;
                }
        };

        typedef Vector2D<int>          Vector2Di;
        typedef Vector2D<float>          Vector2Df;
        typedef Vector2D<unsigned int>          Vector2Du;

    }

#endif
