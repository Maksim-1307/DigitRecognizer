#pragma once

#include "Image.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "./include/stb_image.h"

#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "./include/stb_image_resize2.h"


/*
Monochrome JPEG image
*/

class JPEGImage : public Image {
public:
    JPEGImage (const std::string& file_name) : Image(file_name) {
        readFromFile(file_name);
    }
    virtual ~JPEGImage() = default;

    virtual void readFromFile(const std::string& file_name) override {
        try {
            int orig_width = 0;
            int orig_height = 0;
            int channels = 0;

            // 1. Загружаем исходное изображение (запрашиваем 1 канал - Grayscale)
            unsigned char* orig_bytes = stbi_load(file_name.c_str(), &orig_width, &orig_height, &channels, 1);

            if (orig_bytes == nullptr) {
                std::cerr << "Failed to load image: " << file_name << std::endl;
                return;
            }

            // 2. Задаем целевой размер для нейросети (например, классические 28x28)
            // Эти переменные width и height должны быть членами базового класса Image
            width = 28; 
            height = 28;

            // Выделяем буфер под сжатые байты (1 байт на пиксель, так как канал один)
            std::vector<unsigned char> resized_bytes(width * height);

            // 3. Вызываем ресайз из stb
            // Функция stbir_resize_uint8_linear — это самый простой и быстрый способ изменить размер
            stbir_resize_uint8_linear(
                orig_bytes, orig_width, orig_height, 0,          // Что зажимаем, его размеры (0 - шаг строки по умолчанию)
                resized_bytes.data(), width, height, 0,          // Куда зажимаем и новые размеры
                STBIR_1CHANNEL                                   // Указываем, что у нас ровно 1 канал (Grayscale)
            );

            // Оригинальные большие байты нам больше не нужны, чистим память
            stbi_image_free(orig_bytes);

            // 4. Нормируем и инвертируем уже СЖАТЫЙ массив
            size_t final_elements = static_cast<size_t>(width) * height;
            std::vector<float> img_normalized(final_elements);

            for (size_t i = 0; i < final_elements; ++i) {
                float grayscale = static_cast<float>(resized_bytes[i]) / 255.0f;
                
                // Делаем инверсию (белый фон станет 0.0, черная цифра станет 1.0)
                img_normalized[i] = 1.0f - grayscale; 
            }

            raw_data = std::move(img_normalized);
            
            std::cout << "Image " << file_name << " resized from " << orig_width << "x" << orig_height 
                      << " to " << width << "x" << height << " and normalized." << std::endl;

        } catch (const std::exception& e) {
            std::cerr << "Failed to process image: " << file_name << " | " << e.what() << std::endl;
        }
    }
};