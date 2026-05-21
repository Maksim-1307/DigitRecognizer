# 1. Задаем минимальную версию CMake
cmake_minimum_required(VERSION 3.10)

# 2. Название проекта и язык программирования
project(DigitRecognizer LANGUAGES CXX)

# 3. Указываем стандарт C++ (например, C++17)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. Собираем все .cpp файлы из папки src в переменную SOURCES
file(GLOB SOURCES "src/*.cpp")

# Выполняется один раз при запуске `cmake ..`
if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/dataset")
    file(CREATE_LINK 
        "${CMAKE_CURRENT_SOURCE_DIR}/dataset" 
        "${CMAKE_CURRENT_BINARY_DIR}/dataset" 
        SYMBOLIC
    )
endif()

add_executable(digit ${SOURCES})