// decoder.h - Fractal image decoder
#pragma once
#include "fractal_types.h"

namespace fractal {

class FractalDecoder {
public:
    FractalDecoder() = default;
    
    Image decode(
        const std::vector<Mapping>& mappings,
        int width, int height,
        const CompressionParams& params
    );
};

}  // namespace fractal
