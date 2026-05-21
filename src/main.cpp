#include <iostream>

#define IMAGE_WIDTH 90
#define IMAGE_HEIGHT 140

#include "Image.hpp"
#include "JPEGImage.hpp"
#include "DenseLayer.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <image-file>" << std::endl;
        return 1;
    }
    std::string file_name = argv[1];

    JPEGImage img(file_name);

    for (size_t i = 0; i < img.getRawData().size(); ++i) {
        std::cout << img.getRawData()[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "Width: " << img.getWidth() << std::endl;
    std::cout << "Height: " << img.getHeight() << std::endl;

    DenseLayer<float, IMAGE_WIDTH, IMAGE_HEIGHT> layer;
    return 0;
}