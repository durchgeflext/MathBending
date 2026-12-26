#pragma once

#include <cmath>

#include "MathBending/linear_algebra/Matrix.hpp"

namespace MathBending {
    template<typename T>
    struct detail::Matrix<T, 3, 1> {
        union {
            std::array<T, 3> data;
            struct {T x, y, z;};
            struct {T r, g, b;};
        };

        constexpr Matrix() = default;
        constexpr Matrix(Matrix& mat) = default;
        constexpr Matrix(Matrix&& mat) = default;
        constexpr ~Matrix() = default;

        explicit constexpr Matrix(T value) : data{value, value, value} {}

        constexpr Matrix(T x, T y) : x(x), y(y), z(0) {}
        constexpr Matrix(T x, T y, T z) : x(x), y(y), z(z) {}

        constexpr Matrix(const std::initializer_list<T>& values) {
            assert(values.size() == 3);
            x = values[0];
            y = values[1];
            z = values[2];
        }

        explicit constexpr Matrix(const std::vector<T>& values) {
            assert(values.size() == 3);
            x = values[0];
            y = values[1];
            z = values[2];
        }

        explicit constexpr Matrix(const std::array<T, 3>& values) : data(values) {}

        explicit constexpr Matrix(const Vec2<T>& values) : x(values.x), y(values.y), z(0) {}


        //Assignment
        constexpr Matrix& operator=(const Matrix&) = default;
        constexpr Matrix& operator=(Matrix&&) = default;

        //Arithmetic
        //Add
        constexpr Matrix operator + () {
            return {+x, +y, +z};
        }

        constexpr Matrix operator + (const Matrix& other) const {
            return {x + other.x, y + other.y, z + other.z};
        }

        constexpr Matrix& operator += (const Matrix& other) {
            *this = *this + other;
            return *this;
        }

        //Sub
        constexpr Matrix operator - () const {
            return {-x, -y, -z};
        }

        constexpr Matrix operator - (const Matrix& other) const {
            return {x - other.x, y - other.y, z - other.z};
        }

        constexpr Matrix& operator -= (const Matrix& other) {
            *this = *this - other;
            return *this;
        }

        //scalarMul
        constexpr Matrix operator * (const T& scalar) const {
            return {scalar * x, scalar * y, scalar * z};
        }

        constexpr Matrix& operator * (const T& scalar) {
            *this = *this * scalar;
            return *this;
        }

        constexpr T dot(const Matrix& other) const {
            return {x * other.x + y * other.y + z * other.z};
        }

        constexpr Matrix cross(const Matrix& other) const {
            return {y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x};
        }

        //Access
        constexpr T operator[](const size_t pos) const {
            return data[pos];
        }

        constexpr T& operator[](const size_t pos) {
            return data[pos];
        }

        // Other functions
        constexpr T length() const {
            return std::sqrt(x* x + y * y + z * z);
        }

        constexpr Matrix get_normalized() const {
            //TODO: Fast inverse square root?
            return 1. / length() * *this;
        }

        constexpr void normalize() {
            *this = 1. / length() * *this;
        }
    };
    template<typename T>
    using Vec3 = detail::Matrix<T, 3, 1>;

    template<typename T>
    static T length(const Vec3<T>& vec) {
        return vec.length();
    }

    template<typename T, size_t N_>
    static Vec3<T> normalize(const Vec3<T>& vec) {
        return vec.get_normalized();
    }
}