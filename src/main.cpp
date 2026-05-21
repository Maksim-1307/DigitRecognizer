#include <iostream>
#include <random>
#include <algorithm>

#define IMAGE_WIDTH 28
#define IMAGE_HEIGHT 28

#include "Image.hpp"
#include "JPEGImage.hpp"
#include "DenseLayer.hpp"
#include "DataPreparer.hpp"
#include "NeuralNetwork.hpp"
#include "utils.hpp"

Vector <float, 784> castToVector(const std::vector<float>& data) {
    Vector<float, 784> result;
    if (data.size() != 784) {
        std::cerr << "Invalid data size" << std::endl;
        return result;
    }
    for (size_t i = 0; i < data.size(); ++i) {
        result[i] = data[i];
    }
    return result;
}

int getClassId(const Vector<float, 10>& output) {
    float max = output[0];
    int class_id = 0;
    for (size_t i = 1; i < 10; ++i) {
        if (output[i] > max) {
            max = output[i];
            class_id = i;
        }
    }
    return class_id;
}

int main() {
    // Prepare data
    DataPreparer data_preparer;
    data_preparer.prepare("/Users/maksimmaltsev/Projects/digit-recognizer/build/dataset");

    // Create neural network
    NeuralNetwork<float, IMAGE_WIDTH * IMAGE_HEIGHT, 78, 10> nn;

    // Train neural network
    int epoch = 10;
    std::cout << "\n\n=== Training neural network ===\n" << std::endl;
    std::random_device rd;
    std::mt19937 g(rd());
    for (int e = 0; e < epoch; ++e) {
        std::shuffle(data_preparer.train_data.begin(), data_preparer.train_data.end(), g);
        std::cout << "Epoch " << e + 1 << "/" << epoch << std::endl;
        for (size_t i = 0; i < data_preparer.train_data.size(); ++i) {
            TrainTuple* tuple = data_preparer.train_data[i];
            auto data = castToVector(tuple->image->getRawData());

            auto expected_output = Vector<float, 10>(static_cast<float>(0.0f));
            expected_output[tuple->class_id] = static_cast<float>(1.0f);
            nn.train(data, expected_output, 0.01f);
            drawProgressBar(static_cast<double>(i) / data_preparer.train_data.size() * 100.0);
        }
        double accuracy = 0.0;
        for (size_t i = 0; i < data_preparer.test_data.size(); ++i) {
            TrainTuple* tuple = data_preparer.test_data[i];
            auto data = castToVector(tuple->image->getRawData());
            auto output = nn.predict(data);
            int predicted_class_id = getClassId(output);
            if (predicted_class_id == tuple->class_id) {
                accuracy += 1.0;
            }
        }
        accuracy /= data_preparer.test_data.size();
        std::cout << "\nAccuracy: " << accuracy * 100.0f << "%\n" << std::endl;
    }
    return 0;
}