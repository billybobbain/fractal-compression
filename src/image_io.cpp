// image_io.cpp - Image file I/O implementation
#include "image_io.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cmath>

namespace fractal {

Image loadPGM(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return Image();
    }
    
    std::string magic;
    int width, height, maxval;
    
    file >> magic;
    if (magic != "P5" && magic != "P2") {
        std::cerr << "Error: Not a valid PGM file (expecting P5 or P2)" << std::endl;
        return Image();
    }
    
    file >> width >> height >> maxval;
    file.ignore(1);  // Skip newline
    
    Image img(width, height);
    
    if (magic == "P5") {
        // Binary format
        std::vector<uint8_t> buffer(width * height);
        file.read(reinterpret_cast<char*>(buffer.data()), buffer.size());
        
        for (size_t i = 0; i < buffer.size(); ++i) {
            img.data()[i] = buffer[i] / static_cast<float>(maxval);
        }
    } else {
        // ASCII format
        for (size_t i = 0; i < img.data().size(); ++i) {
            int val;
            file >> val;
            img.data()[i] = val / static_cast<float>(maxval);
        }
    }
    
    return img;
}

void savePGM(const Image& img, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot write to file " << filename << std::endl;
        return;
    }
    
    file << "P5\n" << img.width() << " " << img.height() << "\n255\n";
    
    for (float val : img.data()) {
        uint8_t byte = static_cast<uint8_t>(std::clamp(val * 255.0f, 0.0f, 255.0f));
        file.write(reinterpret_cast<const char*>(&byte), 1);
    }
}

void saveMappings(const std::vector<Mapping>& mappings, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot write to file " << filename << std::endl;
        return;
    }
    
    uint32_t count = mappings.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    for (const auto& m : mappings) {
        file.write(reinterpret_cast<const char*>(&m.domain_x), sizeof(int));
        file.write(reinterpret_cast<const char*>(&m.domain_y), sizeof(int));
        file.write(reinterpret_cast<const char*>(&m.range_x), sizeof(int));
        file.write(reinterpret_cast<const char*>(&m.range_y), sizeof(int));
        file.write(reinterpret_cast<const char*>(&m.transform.scale), sizeof(float));
        file.write(reinterpret_cast<const char*>(&m.transform.offset), sizeof(float));
        file.write(reinterpret_cast<const char*>(&m.transform.rotation), sizeof(int));
        file.write(reinterpret_cast<const char*>(&m.transform.flip_h), sizeof(bool));
        file.write(reinterpret_cast<const char*>(&m.transform.flip_v), sizeof(bool));
        file.write(reinterpret_cast<const char*>(&m.error), sizeof(float));
    }
}

std::vector<Mapping> loadMappings(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return {};
    }
    
    uint32_t count;
    file.read(reinterpret_cast<char*>(&count), sizeof(count));
    
    std::vector<Mapping> mappings(count);
    for (auto& m : mappings) {
        file.read(reinterpret_cast<char*>(&m.domain_x), sizeof(int));
        file.read(reinterpret_cast<char*>(&m.domain_y), sizeof(int));
        file.read(reinterpret_cast<char*>(&m.range_x), sizeof(int));
        file.read(reinterpret_cast<char*>(&m.range_y), sizeof(int));
        file.read(reinterpret_cast<char*>(&m.transform.scale), sizeof(float));
        file.read(reinterpret_cast<char*>(&m.transform.offset), sizeof(float));
        file.read(reinterpret_cast<char*>(&m.transform.rotation), sizeof(int));
        file.read(reinterpret_cast<char*>(&m.transform.flip_h), sizeof(bool));
        file.read(reinterpret_cast<char*>(&m.transform.flip_v), sizeof(bool));
        file.read(reinterpret_cast<char*>(&m.error), sizeof(float));
    }
    
    return mappings;
}

Image createTestImage(int width, int height, const std::string& pattern) {
    Image img(width, height);
    
    if (pattern == "gradient") {
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                img.at(i, j) = (i + j) / static_cast<float>(width + height);
            }
        }
    } else if (pattern == "checkerboard") {
        int block_size = 16;
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                bool black = ((i / block_size) + (j / block_size)) % 2 == 0;
                img.at(i, j) = black ? 0.0f : 1.0f;
            }
        }
    } else if (pattern == "circles") {
        float cx = width / 2.0f;
        float cy = height / 2.0f;
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                float dx = j - cx;
                float dy = i - cy;
                float dist = std::sqrt(dx*dx + dy*dy);
                img.at(i, j) = std::sin(dist * 0.1f) * 0.5f + 0.5f;
            }
        }
    }
    
    return img;
}

}  // namespace fractal
