#pragma once

#include <vector>
#include "Image.hpp"

struct TrainTuple {
    Image* image;
    int class_id; // 0 - 9 (digits)
};

class DataPreparer {
public:
    std::vector<TrainTuple*> total_data;
    std::vector<TrainTuple*> train_data;
    std::vector<TrainTuple*> test_data;
    void load_data(const std::string& dataset_path);
    void split_data(float train_ratio);

    DataPreparer() = default;
    ~DataPreparer() = default;

    void prepare(const std::string& dataset_path) {
        load_data(dataset_path);
        split_data(0.8f);
    }
};