// image_io.h - Image file I/O utilities
#pragma once
#include "fractal_types.h"
#include <string>

namespace fractal {

// PGM image format (simple grayscale)
Image loadPGM(const std::string& filename);
void savePGM(const Image& img, const std::string& filename);

// Compressed mapping format
void saveMappings(const std::vector<Mapping>& mappings, const std::string& filename);
std::vector<Mapping> loadMappings(const std::string& filename);

// Generate test images
Image createTestImage(int width, int height, const std::string& pattern = "gradient");

}  // namespace fractal
