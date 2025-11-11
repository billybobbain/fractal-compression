// transform.cpp - Affine transformation implementation
#include "fractal_types.h"

namespace fractal {

ImageBlock AffineTransform::rotate(const ImageBlock& block, int degrees) {
    if (degrees == 90) {
        ImageBlock result(0, 0, block.height, block.width);
        for (int i = 0; i < block.height; ++i) {
            for (int j = 0; j < block.width; ++j) {
                result.at(j, block.height - 1 - i) = block.at(i, j);
            }
        }
        return result;
    } else if (degrees == 180) {
        ImageBlock result = block;
        std::reverse(result.pixels.begin(), result.pixels.end());
        return result;
    } else if (degrees == 270) {
        ImageBlock result(0, 0, block.height, block.width);
        for (int i = 0; i < block.height; ++i) {
            for (int j = 0; j < block.width; ++j) {
                result.at(block.width - 1 - j, i) = block.at(i, j);
            }
        }
        return result;
    }
    return block;
}

ImageBlock AffineTransform::apply(const ImageBlock& source) const {
    ImageBlock result = source;
    
    // Apply geometric transformations first
    if (flip_h) {
        for (int i = 0; i < result.height; ++i) {
            for (int j = 0; j < result.width / 2; ++j) {
                std::swap(result.at(i, j), result.at(i, result.width - 1 - j));
            }
        }
    }
    
    if (flip_v) {
        for (int i = 0; i < result.height / 2; ++i) {
            for (int j = 0; j < result.width; ++j) {
                std::swap(result.at(i, j), result.at(result.height - 1 - i, j));
            }
        }
    }
    
    if (rotation != 0) {
        result = rotate(result, rotation);
    }
    
    // Apply contrast and brightness
    for (float& p : result.pixels) {
        p = scale * p + offset;
        p = std::clamp(p, 0.0f, 1.0f);
    }
    
    return result;
}

}  // namespace fractal
