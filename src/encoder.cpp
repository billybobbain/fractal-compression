// encoder.cpp - Fractal image encoder implementation
#include "encoder.h"
#include <iostream>

namespace fractal {

std::vector<Mapping> FractalEncoder::encode(const Image& image, const CompressionParams& params) {
    std::vector<Mapping> mappings;
    
    int block_count = 0;
    int total_blocks = (image.height() / params.range_size) * (image.width() / params.range_size);
    
    // Partition into range blocks
    for (int y = 0; y < image.height(); y += params.range_size) {
        for (int x = 0; x < image.width(); x += params.range_size) {
            int block_w = std::min(params.range_size, image.width() - x);
            int block_h = std::min(params.range_size, image.height() - y);
            
            if (block_w < params.range_size / 2 || block_h < params.range_size / 2) {
                continue;  // Skip small edge blocks
            }
            
            ImageBlock range = image.extractBlock(x, y, block_w, block_h);
            Mapping best = findBestMapping(image, range, x, y, params);
            mappings.push_back(best);
            
            block_count++;
            if (block_count % 10 == 0) {
                std::cout << "\rEncoding: " << (block_count * 100 / total_blocks) << "% " << std::flush;
            }
        }
    }
    std::cout << "\rEncoding: 100% ✓" << std::endl;
    
    return mappings;
}

Mapping FractalEncoder::findBestMapping(
    const Image& image,
    const ImageBlock& range,
    int range_x, int range_y,
    const CompressionParams& params
) {
    Mapping best;
    best.range_x = range_x;
    best.range_y = range_y;
    best.error = std::numeric_limits<float>::max();
    
    // Search all possible domain blocks
    for (int dy = 0; dy < image.height() - params.domain_size; dy += params.domain_step) {
        for (int dx = 0; dx < image.width() - params.domain_size; dx += params.domain_step) {
            ImageBlock domain = image.extractBlock(dx, dy, params.domain_size, params.domain_size);
            
            // Downsample domain to range size
            ImageBlock domain_scaled = domain.downsample(range.width, range.height);
            
            // Try all 8 geometric transformations
            for (int rot : {0, 90, 180, 270}) {
                for (bool flip_h : {false, true}) {
                    for (bool flip_v : {false, true}) {
                        AffineTransform transform;
                        transform.rotation = rot;
                        transform.flip_h = flip_h;
                        transform.flip_v = flip_v;
                        
                        // Apply geometric transform
                        ImageBlock transformed = transform.apply(domain_scaled);
                        
                        // Compute optimal scale and offset
                        auto [scale, offset] = computeOptimalScaleOffset(transformed, range);
                        transform.scale = scale;
                        transform.offset = offset;
                        
                        // Apply full transform and compute error
                        ImageBlock final = transform.apply(domain_scaled);
                        float error = computeMSE(final, range);
                        
                        if (error < best.error) {
                            best.error = error;
                            best.domain_x = dx;
                            best.domain_y = dy;
                            best.transform = transform;
                        }
                    }
                }
            }
        }
    }
    
    return best;
}

}  // namespace fractal
