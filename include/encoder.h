// encoder.h - Fractal image encoder
#pragma once
#include "fractal_types.h"
#include <limits>

namespace fractal {

class FractalEncoder {
public:
    FractalEncoder() = default;
    
    std::vector<Mapping> encode(const Image& image, const CompressionParams& params);

private:
    Mapping findBestMapping(
        const Image& image,
        const ImageBlock& range,
        int range_x, int range_y,
        const CompressionParams& params
    );
};

}  // namespace fractal
