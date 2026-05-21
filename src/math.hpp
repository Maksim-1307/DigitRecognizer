#pragma once

#include <cmath>

/*
Mathematical functions
*/

template <typename T>
inline T fast_random_01() {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    return static_cast<T>(gen()) / gen.max();
}

template <typename T>
inline T sigmoid(T x) {
    return 1.0f / (1.0f + std::exp(-x));
}

template <typename T>
inline T sigmoid_derivative(T x) {
    return x * (1.0f - x);
}

template <typename T>
inline T fast_random_xavier(int input_size, int output_size) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<T> dis(static_cast<T>(-1.0f), static_cast<T>(1.0f));
    
    T limit = std::sqrt(6.0f) / std::sqrt(static_cast<T>(input_size + output_size));
    
    return dis(gen) * limit;
}