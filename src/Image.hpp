#pragma once

#include <vector>

class Image {
protected:
    std::vector<float> raw_data;
    int width;
    int height;
public:
    Image (const std::string& file_name) {}
    virtual ~Image() = default;

    std::vector<float> getRawData() const { return raw_data; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
    virtual void readFromFile(const std::string& file_name) = 0;

};