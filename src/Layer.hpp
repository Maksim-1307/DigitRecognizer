#pragma once

#include <array>
#include "Vector.hpp"

/*
Layer interface
*/
template <typename T, int INPUT_SIZE, int OUTPUT_SIZE>
class Layer {
protected:
    Vector<T, INPUT_SIZE> input;
    Vector<T, OUTPUT_SIZE> output;
    std::array<Vector<T, INPUT_SIZE>, OUTPUT_SIZE> weights;
    Vector<T, OUTPUT_SIZE> bias;
    virtual T activation_function(T x) = 0;
    virtual T activation_function_derivative(T x) = 0;
    virtual Vector<T, OUTPUT_SIZE> activation_function_derivative(const Vector<T, OUTPUT_SIZE>& x) {
        Vector<T, OUTPUT_SIZE> result(static_cast<T>(0.0f));
        for (size_t i = 0; i < OUTPUT_SIZE; ++i) {
            result[i] = activation_function_derivative(x[i]);
        }
        return result;
    }
public:
    Layer() = default;
    virtual ~Layer() = default;

    virtual Vector<T, OUTPUT_SIZE> propagate_forward(const Vector<T, INPUT_SIZE>& input) = 0;
    virtual Vector<T, INPUT_SIZE> propagate_backward(const Vector<T, OUTPUT_SIZE>& next_error, T learning_rate) = 0;
};