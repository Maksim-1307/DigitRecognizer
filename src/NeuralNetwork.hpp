#pragma once

#include "DenseLayer.hpp"
#include "Vector.hpp"

/*
Neural network
*/

template <typename T, int INPUT_SIZE, int HIDDEN_SIZE, int OUTPUT_SIZE>
class NeuralNetwork {
protected:
    // Input 28x28 = 784 -> Hidden 78 -> Output 10
    DenseLayer<T, INPUT_SIZE, HIDDEN_SIZE> hidden_layer;
    DenseLayer<T, HIDDEN_SIZE, OUTPUT_SIZE> output_layer;
public:
    NeuralNetwork() = default;
    ~NeuralNetwork() = default;

    void train(const Vector<T, INPUT_SIZE>& input, const Vector<T, OUTPUT_SIZE>& expected_output, T learning_rate) {
        // 1. Propagate forward
        Vector<T, HIDDEN_SIZE> hidden_layer_output = hidden_layer.propagate_forward(input);
        Vector<T, OUTPUT_SIZE> output_layer_output = output_layer.propagate_forward(hidden_layer_output);

        // 2. Calculate error (Expected - Real)
        Vector<T, OUTPUT_SIZE> error = expected_output - output_layer_output;

        // 3. Propagate backward
        Vector<T, HIDDEN_SIZE> hidden_layer_error = output_layer.propagate_backward(error, learning_rate);
        hidden_layer.propagate_backward(hidden_layer_error, learning_rate);
    }

    Vector<T, OUTPUT_SIZE> predict(const Vector<T, INPUT_SIZE>& input) {
        Vector<T, HIDDEN_SIZE> hidden_layer_output = hidden_layer.propagate_forward(input);
        return output_layer.propagate_forward(hidden_layer_output);
    }
};