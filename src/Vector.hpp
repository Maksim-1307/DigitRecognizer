#pragma once

#include <array>

/*
Mathematical vector
*/
template <typename T, size_t N>
class Vector {
protected:
    std::array<T, N> data;
public:
    Vector() = default;
    Vector(const std::array<T, N>& data) : data(data) {}
    Vector(std::array<T, N>&& data) : data(std::move(data)) {}
    Vector(const T value) {
        for (size_t i = 0; i < N; ++i) {
            data[i] = value;
        }
    }

    int size() const { return N; }
    const T& operator[](size_t index) const { return data[index]; }
    T& operator[](size_t index) { return data[index]; }

    Vector operator+(const Vector& other) const {
        Vector result;
        for (size_t i = 0; i < N; ++i) {
            result[i] = data[i] + other[i];
        }
        return result;
    }

    Vector operator-(const Vector& other) const {
        Vector result;
        for (size_t i = 0; i < N; ++i) {
            result[i] = data[i] - other[i];
        }
        return result;
    }

    Vector operator*(const T& scalar) const {
        Vector result;
        for (size_t i = 0; i < N; ++i) {
            result[i] = data[i] * scalar;
        }
        return result;
    }

    T operator*(const Vector& other) const {
        T result = static_cast<T>(0.0f);
        for (size_t i = 0; i < N; ++i) {
            result += data[i] * other[i];
        }
        return result;
    }

    // Explicit element-wise multiplication for backpropagation
    Vector element_wise(const Vector& other) const {
        Vector result;
        for (size_t i = 0; i < N; ++i) {
            result[i] = data[i] * other[i];
        }
        return result;
    }
};