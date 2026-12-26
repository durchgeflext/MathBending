#pragma once

#include <cassert>
#include <cmath>

#include "Matrix.hpp"

namespace MathBending {
    template<typename T, size_t N_>
    struct detail::Matrix<T, N_, 1> {
        std::array<T, N_> data;

        constexpr Matrix() = default;
        constexpr Matrix(Matrix& mat) = default;
        constexpr Matrix(Matrix&& mat) = default;
        constexpr ~Matrix() = default;

        explicit constexpr Matrix(T value) {
            for (size_t i = 0;i < N_; i++) {
                data[i] = value;
            }
        }

        constexpr Matrix(const std::initializer_list<T>& values) {
            //TODO: use contract_asset in c++26
            assert(values.size() <= N_);
            for (size_t i = 0; i < values.size(); i++) {
                data[i] = values.begin()[i];
            }
        }

        explicit constexpr Matrix(const std::vector<T>& values) {
            //TODO: use contract_assert in c++26
            assert(values.size() <= N_);
            for (size_t i = 0; i < values.size(); i++) {
                data[i] = values[i];
            }
        }

        explicit constexpr Matrix(const std::array<T, N_>& values) : data(values) {}

        //Assignment
        constexpr Matrix& operator=(const Matrix&) = default;
        constexpr Matrix& operator=(Matrix&&) = default;

        //Arithmetic
        //Add
        constexpr Matrix operator + () const {
            Matrix res;
            for (size_t i = 0; i < N_; i++) {
                res[i] = +data[i];
            }
            return res;
        }

        constexpr Matrix operator + (const Matrix& other) const {
            Matrix res;
            for (size_t i = 0; i < N_; i++) {
                res[i] = data[i] + other.data[i];
            }
            return res;
        }

        constexpr Matrix& operator += (const Matrix& other) {
            *this = *this + other;
            return *this;
        }

        //Sub
        constexpr Matrix operator - () const {
            Matrix res;
            for (size_t i = 0; i < N_; i++) {
                res[i] = -data[i];
            }
            return res;
        }

        constexpr Matrix operator - (const Matrix& other) const {
            Matrix res;
            for (size_t i = 0; i < N_; i++) {
                res[i] = data[i] - other.data[i];
            }
            return res;
        }

        constexpr Matrix& operator -= (const Matrix& other) {
            *this = *this - other;
            return *this;
        }

        //scalarMul
        constexpr Matrix operator * (const T& scalar) const {
            Matrix res;
            for (size_t i = 0; i < N_; i++) {
                res[i] = data[i] * scalar;
            }
            return res;
        }

        constexpr Matrix& operator * (const T& scalar) {
            *this = *this * scalar;
            return *this;
        }

        //dot
        constexpr T dot(const Matrix& other) const {
            T sum = 0;
            for (size_t i = 0; i < N_; i++) {
                sum += data[i] * other.data[i];
            }
            return sum;
        }

        //Access
        constexpr T operator [](const size_t pos) const {
            return data[pos];
        }

        constexpr T& operator[](const size_t pos) {
            return data[pos];
        }

        // Other functions
        constexpr T length() const {
            T sum{0};
            for (auto value : data) {
                sum += value * value;
            }
            return std::sqrt(sum);
        }

        constexpr Matrix get_normalized() const {
            //TODO: Fast inverse square root?
            return 1. / length() * *this;
        }

        constexpr void normalize() {
            *this = 1. / length() * *this;
        }
    };

    template<typename T, size_t N_>
    using Vec = detail::Matrix<T,N_,1>;

    template<typename T, size_t N_>
    static T length(const Vec<T, N_>& vec) {
        return vec.length();
    }

    template<typename T, size_t N_>
    static Vec<T, N_> normalize(const Vec<T, N_>& vec) {
        return vec.get_normalized();
    }
}
