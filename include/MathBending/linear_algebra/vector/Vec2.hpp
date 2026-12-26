#pragma once

#include <cmath>

#include "MathBending/linear_algebra/Matrix.hpp"

namespace MathBending {
    template<typename T>
    struct detail::Matrix<T, 2, 1> {
        union {
            std::array<T, 2> data;
            struct {T x, y;};
            struct {T u, v;};
        };

        constexpr Matrix() = default;
        constexpr Matrix(Matrix& mat) = default;
        constexpr Matrix(Matrix&& mat) = default;
        constexpr ~Matrix() = default;

        explicit constexpr Matrix(T value) : data{value,value} {}

        constexpr Matrix(T x, T y) : x(x), y(y) {}

        constexpr Matrix(const std::initializer_list<T>& values) {
            assert(values.size() == 2);
            x = values[0];
            y = values[1];
        }

        explicit constexpr Matrix(const std::vector<T>& values) {
            //TODO: Use contract_assert in c++26
            assert(values.size == 2);
            x = values[0];
            y = values[1];
        }

        explicit constexpr Matrix(const std::array<T, 2>& values) : data(values) {}

        //Assignment
        constexpr Matrix& operator=(const Matrix&) = default;
        constexpr Matrix& operator=(Matrix&&) = default;


        //Arithmetic
        //Add
        constexpr Matrix operator + () {
            return {+x, +y};
        }

        constexpr Matrix operator + (const Matrix& other) const {
            return {x + other.x, y + other.y};
        }

        constexpr Matrix& operator += (const Matrix& other) {
            *this = *this + other;
            return *this;
        }

        //Sub
        constexpr Matrix operator - () const {
            return {-x, -y};
        }

        constexpr Matrix operator - (const Matrix& other) const {
            return {x - other.x, y - other.y};
        }

        constexpr Matrix& operator -= (const Matrix& other) {
            *this = *this - other;
            return *this;
        }

        //scalarMul
        constexpr Matrix operator * (const T& scalar) const {
            return {scalar * x, scalar * y};
        }

        constexpr Matrix& operator * (const T& scalar) {
            *this = *this * scalar;
            return *this;
        }

        //dot
        constexpr T dot(const Matrix& other) const {
            return {x * other.x + y * other.y};
        }

        //"cross" Computes the area of the parallelogram spanned by this and other
        constexpr T cross(const Matrix& other) const {
            return x * other.y - y * other.x;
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
            return std::sqrt(x* x + y * y);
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
    using Vec2 = detail::Matrix<T, 2, 1>;

    template<typename T>
    static T length(const Vec2<T>& vec) {
        return vec.length();
    }

    template<typename T, size_t N_>
    static Vec2<T> normalize(const Vec2<T>& vec) {
        return vec.get_normalized();
    }
}