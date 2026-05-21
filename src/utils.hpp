#pragma once

#include <iostream>
#include <string>
#include <thread>
#include <chrono>

// Function to draw progress bar
inline void drawProgressBar(double percentage, int width = 30) {

    if (percentage < 0) percentage = 0;
    if (percentage > 100) percentage = 100;

    int progress = static_cast<int>((percentage / 100.0) * width);

    // [████████████░░░░░░░░░░░░░] 50.0%
    std::string bar = "[";
    for (int i = 0; i < width; ++i) {
        if (i < progress) {
            bar += "█";
        } else {
            bar += "░";
        }
    }
    bar += "]";

    std::cout << "\r" << bar << " ";
    std::printf("%5.1f%%", percentage); 
    std::cout << std::flush;
}
