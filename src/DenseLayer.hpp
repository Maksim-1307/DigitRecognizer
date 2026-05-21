#pragma once

#include <array>
#include <random>
#include "Layer.hpp"
#include "math.hpp"

/*
Dense layer
*/

template <typename T, int INPUT_SIZE, int OUTPUT_SIZE>
class DenseLayer : public Layer<T, INPUT_SIZE, OUTPUT_SIZE> {
protected:
    T activation_function(T x) override {
        return sigmoid<T>(x);
    }

    T activation_function_derivative(T x) override {
        return sigmoid_derivative<T>(x);
    }
public:
    DenseLayer() {
        // Initialize weights and bias
        for (size_t i = 0; i < OUTPUT_SIZE; ++i) {
            for (size_t j = 0; j < INPUT_SIZE; ++j) {
                this->weights[i][j] = fast_random_xavier<T>(INPUT_SIZE, OUTPUT_SIZE);
            }
        }
        this->bias = Vector<T, OUTPUT_SIZE>(static_cast<T>(0.0f));
    }

    virtual Vector<T, OUTPUT_SIZE> propagate_forward(const Vector<T, INPUT_SIZE>& prev_values) override {
        this->input = prev_values;
        for (size_t i = 0; i < OUTPUT_SIZE; ++i) {
            this->output[i] = activation_function(this->weights[i] * prev_values + this->bias[i]);
        }
        return this->output;
    }

    virtual Vector<T, INPUT_SIZE> propagate_backward(const Vector<T, OUTPUT_SIZE>& next_error, T learning_rate) override {
        // Use element_wise instead of * (dot product) to get specific gradients for each neuron
        Vector<T, OUTPUT_SIZE> delta = next_error.element_wise(Layer<T, INPUT_SIZE, OUTPUT_SIZE>::activation_function_derivative(this->output));
        
        // Calculate error for the previous layer - to be propagated back
        Vector<T, INPUT_SIZE> prev_error(static_cast<T>(0.0f));
        for (size_t i = 0; i < INPUT_SIZE; ++i) {
            for (size_t j = 0; j < OUTPUT_SIZE; ++j) {
                prev_error[i] += this->weights[j][i] * delta[j];
            }
        }
        // Update weights to minimize the current error
        for (size_t i = 0; i < OUTPUT_SIZE; ++i) {
            this->weights[i] = this->weights[i] + this->input * (delta[i] * learning_rate);
        }
        // Update bias to minimize the current error
        this->bias = this->bias + delta * learning_rate;

        return prev_error;
    }    
};