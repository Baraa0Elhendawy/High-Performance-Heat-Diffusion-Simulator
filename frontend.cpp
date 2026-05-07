#include "globals.h"



static void temperatureToColor(float t, unsigned char& r, unsigned char& g, unsigned char& b) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;

    if (t < 0.2f) {
        float s = t / 0.2f; 
        r = 0;
        g = 0;
        b = static_cast<unsigned char>(255 * s);
    } else if (t < 0.4f) {
        float s = (t - 0.2f) / 0.2f;
        r = 0;
        g = static_cast<unsigned char>(255 * s);
        b = 255;
    } else if (t < 0.6f) {
        float s = (t - 0.4f) / 0.2f;
        r = 0;
        g = 255;
        b = static_cast<unsigned char>(255 * (1.0f - s));
    } else if (t < 0.8f) {
        float s = (t - 0.6f) / 0.2f;
        r = static_cast<unsigned char>(255 * s);
        g = 255;
        b = 0;
    } else if (t < 1.0f) {
        float s = (t - 0.8f) / 0.2f;
        r = 255;
        g = static_cast<unsigned char>(255 * (1.0f - s));
        b = 0;
    } else { 
        r = 255;
        g = 255;
        b = 255;
    }
}

void save_ppm(const char* filename, float grid[][C]) {
    
    float max_temp = 0.0f;
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            if (grid[i][j] > max_temp) max_temp = grid[i][j];
        }
    }
    if (max_temp == 0.0f) max_temp = 1.0f; 

    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing.\n";
        return;
    }

    
    file << "P6\n" << C << " " << R << "\n255\n";

    
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            float t = grid[i][j] / max_temp;
            unsigned char r, g, b;
            temperatureToColor(t, r, g, b);
            file.put(static_cast<char>(r));
            file.put(static_cast<char>(g));
            file.put(static_cast<char>(b));
        }
    }
    file.close();
    std::cout << "Image saved: " << filename << " (max temp = " << max_temp << ")\n";
}