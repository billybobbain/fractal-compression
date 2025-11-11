// basic_demo.cpp - Fractal compression example
#include "encoder.h"
#include "decoder.h"
#include "image_io.h"
#include <iostream>
#include <chrono>

int main(int argc, char** argv) {
    std::cout << "Fractal Image Compression Demo\n";
    std::cout << "================================\n\n";
    
    // Load or create image
    fractal::Image img;
    std::string input_file;
    
    if (argc >= 2) {
        input_file = argv[1];
        std::cout << "Loading image: " << input_file << "\n";
        img = fractal::loadPGM(input_file);
        if (img.width() == 0) {
            std::cerr << "Failed to load image. Creating test pattern instead.\n";
            img = fractal::createTestImage(256, 256, "circles");
            input_file = "test_circles.pgm";
            fractal::savePGM(img, input_file);
        }
    } else {
        std::cout << "No input file specified. Creating test pattern.\n";
        img = fractal::createTestImage(256, 256, "circles");
        input_file = "test_circles.pgm";
        fractal::savePGM(img, input_file);
    }
    
    std::cout << "Image size: " << img.width() << "x" << img.height() << "\n\n";
    
    // Configure compression
    fractal::CompressionParams params;
    params.range_size = 8;
    params.domain_size = 16;
    params.domain_step = 4;  // Faster search
    params.max_iterations = 10;
    
    std::cout << "Compression Parameters:\n";
    std::cout << "  Range size: " << params.range_size << "x" << params.range_size << "\n";
    std::cout << "  Domain size: " << params.domain_size << "x" << params.domain_size << "\n";
    std::cout << "  Domain step: " << params.domain_step << "\n";
    std::cout << "  Max iterations: " << params.max_iterations << "\n\n";
    
    // Encode
    auto start_encode = std::chrono::high_resolution_clock::now();
    fractal::FractalEncoder encoder;
    auto mappings = encoder.encode(img, params);
    auto end_encode = std::chrono::high_resolution_clock::now();
    auto encode_time = std::chrono::duration_cast<std::chrono::milliseconds>(end_encode - start_encode).count();
    
    std::string compressed_file = "compressed.fic";
    fractal::saveMappings(mappings, compressed_file);
    
    std::cout << "\nEncoding Results:\n";
    std::cout << "  Number of mappings: " << mappings.size() << "\n";
    std::cout << "  Encoding time: " << encode_time << " ms\n";
    std::cout << "  Compressed file: " << compressed_file << "\n";
    
    // Calculate compression stats
    size_t original_size = img.width() * img.height();
    size_t compressed_size = mappings.size() * (4 * sizeof(int) + 3 * sizeof(float) + sizeof(int) + 2);
    float ratio = static_cast<float>(original_size) / compressed_size;
    std::cout << "  Compression ratio: " << ratio << ":1\n";
    
    // Decode
    std::cout << "\n";
    auto start_decode = std::chrono::high_resolution_clock::now();
    fractal::FractalDecoder decoder;
    fractal::Image decoded = decoder.decode(mappings, img.width(), img.height(), params);
    auto end_decode = std::chrono::high_resolution_clock::now();
    auto decode_time = std::chrono::duration_cast<std::chrono::milliseconds>(end_decode - start_decode).count();
    
    std::string output_file = "decoded.pgm";
    fractal::savePGM(decoded, output_file);
    
    std::cout << "\nDecoding Results:\n";
    std::cout << "  Decoding time: " << decode_time << " ms\n";
    std::cout << "  Output file: " << output_file << "\n";
    
    // Compute quality metric
    float mse = 0.0f;
    for (size_t i = 0; i < img.data().size(); ++i) {
        float diff = img.data()[i] - decoded.data()[i];
        mse += diff * diff;
    }
    mse /= img.data().size();
    float psnr = (mse > 0) ? 10.0f * std::log10(1.0f / mse) : 100.0f;
    
    std::cout << "\nQuality Metrics:\n";
    std::cout << "  MSE: " << mse << "\n";
    std::cout << "  PSNR: " << psnr << " dB\n";
    
    std::cout << "\nDone! ✓\n";
    return 0;
}
