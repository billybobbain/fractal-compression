// decoder.cpp - Fractal image decoder implementation
#include "decoder.h"
#include <iostream>

namespace fractal {

Image FractalDecoder::decode(
    const std::vector<Mapping>& mappings,
    int width, int height,
    const CompressionParams& params
) {
    // Start with initial gray image
    Image current(width, height);
    current.fill(0.5f);
    
    // Iterate to convergence
    for (int iter = 0; iter < params.max_iterations; ++iter) {
        Image next(width, height);
        next.fill(0.0f);
        
        for (const auto& mapping : mappings) {
            // Extract domain from current image
            ImageBlock domain = current.extractBlock(
                mapping.domain_x,
                mapping.domain_y,
                params.domain_size,
                params.domain_size
            );
            
            // Determine range size from position
            int range_w = std::min(params.range_size, width - mapping.range_x);
            int range_h = std::min(params.range_size, height - mapping.range_y);
            
            // Downsample domain to range size
            ImageBlock domain_scaled = domain.downsample(range_w, range_h);
            
            // Apply transformation
            ImageBlock transformed = mapping.transform.apply(domain_scaled);
            
            // Place in range position
            next.pasteBlock(transformed, mapping.range_x, mapping.range_y);
        }
        
        current = next;
        std::cout << "\rDecoding iteration: " << (iter + 1) << "/" << params.max_iterations << std::flush;
    }
    std::cout << " ✓" << std::endl;
    
    return current;
}

}  // namespace fractal
