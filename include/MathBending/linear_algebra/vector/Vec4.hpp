#pragma once

#include <cmath>

#include "MathBending/linear_algebra/Matrix.hpp"

namespace MathBending {
    namespace detail {
        template<typename T>
        struct Matrix<T, 4, 1> {
            union {
                std::array<T, 4> data;
                struct {T x, y, z, w;};
                struct {T r, g, b, a;};
            };

            explicit Matrix() = default;
            explicit Matrix(Matrix& mat) = default;
            explicit Matrix(Matrix&& mat) = default;
            ~Matrix() = default;

            explicit Matrix(T value) : data{value, value, value, value} {}

            explicit Matrix(T x, T y) : x(x), y(y), z(0), w(0) {}
            explicit Matrix(T x, T y, T z) : x(x), y(y), z(z), w(0) {}
            explicit Matrix(T x, T y, T z, T w) : x(x), y(y), z(z), w(w) {}

            explicit Matrix(const std::initializer_list<T>& values) {
                static_assert(values.size() == 4);
                x = values[0];
                y = values[1];
                z = values[2];
                w = values[3];
            }

            explicit Matrix(const Vec2<T>& values) : x(values.x), y(values.y), z(0), w(0) {}
            explicit Matrix(const Vec3<T>& values) : x(values.x), y(values.y), z(values.z), w(0) {}


            //Assignment
            Matrix& operator=(Matrix) = default;
            Matrix& operator=(const Matrix&) = default;
            Matrix& operator=(Matrix&&) = default;

            //Arithmetic
            //Add
            Matrix operator + () {
                return {+x, +y, +z, +w};
            }

            Matrix operator + (const Matrix& other) const {
                return {x + other.x, y + other.y, z + other.z, w + other.w};
            }

            Matrix& operator += (const Matrix& other) {
                *this = *this + other;
                return *this;
            }

            //Sub
            Matrix operator - () const {
                return {-x, -y, -z, -w};
            }

            Matrix operator - (const Matrix& other) const {
                return {x - other.x, y - other.y, z - other.z, w - other.w};
            }

            Matrix& operator -= (const Matrix& other) {
                *this = *this - other;
                return *this;
            }

            //scalarMul
            Matrix operator * (const T& scalar) const {
                return {scalar * x, scalar * y, scalar * z, scalar * w};
            }

            Matrix& operator * (const T& scalar) {
                *this = *this * scalar;
                return *this;
            }

            //dot
            T dot(const Matrix& other) const {
                return {x * other.x + y * other.y + z * other.z + w * other.w};
            }

            //Access
            T operator[](const size_t pos) const {
                return data[pos];
            }

            T& operator[](const size_t pos) {
                return data[pos];
            }

            // Other functions
            T length() const {
                return std::sqrt(x* x + y * y + z * z + w * w);
            }

            Matrix get_normalized() const {
                //TODO: Fast inverse square root?
                return 1. / length() * *this;
            }

            void normalize() {
                *this = 1. / length() * *this;
            }
        };
    }
    template<typename T>
    using Vec4 = detail::Matrix<T, 4, 1>;

    template<typename T>
    static T length(const Vec4<T>& vec) {
        return vec.length();
    }

    template<typename T, size_t N_>
    static Vec4<T> normalize(const Vec4<T>& vec) {
        return vec.get_normalized();
    }
}