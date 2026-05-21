#include "DataPreparer.hpp"
#include <iostream>
#include <filesystem>
#include "JPEGImage.hpp"
#include "utils.hpp"
#include <random>
#include <algorithm>

namespace fs = std::filesystem;

// Loads data from the dataset folder
void DataPreparer::load_data(const std::string& dataset_path) {
    /*
    dataset/
        class_0/
            image_0.jpg
            image_1.jpg
            ...
        class_1/
            image_0.jpg
            image_1.jpg
            ...
        ...
    */

    try {
        std::cout << "=== Loading images from dataset folder ===" << std::endl;
        std::cout << "\n";
        // Count total files (to display progress bar)
        size_t total_files = 0;
        for (const auto& dir_entry : fs::directory_iterator(dataset_path)) {
            if (fs::is_directory(dir_entry)) {
                for (const auto& file_entry : fs::directory_iterator(dir_entry.path())) {
                    if (fs::is_regular_file(file_entry)) {
                        total_files++;
                    }
                }
            }
        }
        // Iterate over all subdirectories
        for (const auto& dir_entry : fs::directory_iterator(dataset_path)) {;
            // Iterate over all files in the subdirectory
            for (const auto& file_entry : fs::directory_iterator(dir_entry.path())) {
                std::string file_path = file_entry.path().string();
                int class_id = std::stoi(dir_entry.path().filename().string());
                Image* image = new JPEGImage(file_path);
                TrainTuple* tuple = new TrainTuple{image, class_id};
                total_data.push_back(tuple);
                drawProgressBar(static_cast<double>(total_data.size()) / total_files * 100.0);
            }
        }
        std::cout << "\n\n";
        std::cout << "Loaded " << total_data.size() << " images" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Failed to load data: " << e.what() << std::endl;
    }
}

void DataPreparer::split_data(float train_ratio) {
    std::cout << "\n\n=== Splitting data ===\n" << std::endl;
    
    // Randomly shuffle the data
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(total_data.begin(), total_data.end(), g);

    // Split the data into train and test sets
    size_t train_size = static_cast<size_t>(total_data.size() * train_ratio);
    train_data = std::vector<TrainTuple*>(total_data.begin(), total_data.begin() + train_size);
    test_data = std::vector<TrainTuple*>(total_data.begin() + train_size, total_data.end());

    std::cout << "Train size (" << train_ratio * 100.0f << "%): " << train_data.size() << std::endl;
    std::cout << "Test size (" << 100.0f - train_ratio * 100.0f << "%): " << test_data.size() << std::endl;

    std::cout << "Data split complete" << std::endl;
}