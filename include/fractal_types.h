// fractal_types.h - Core data structures for fractal image compression
#pragma once
#include <vector>
#include <cstdint>
#include <cmath>
#include <algorithm>

namespace fractal {

struct ImageBlock {
    int x, y;
    int width, height;
    std::vector<float> pixels;
    
    ImageBlock() = default;
    ImageBlock(int x, int y, int w, int h) 
        : x(x), y(y), width(w), height(h), pixels(w * h, 0.0f) {}
    
    float& at(int row, int col) {
        return pixels[row * width + col];
    }
    
    const float& at(int row, int col) const {
        return pixels[row * width + col];
    }
    
    float mean() const {
        float sum = 0.0f;
        for (float p : pixels) sum += p;
        return sum / pixels.size();
    }
    
    float variance() const {
        float m = mean();
        float sum_sq = 0.0f;
        for (float p : pixels) {
            float diff = p - m;
            sum_sq += diff * diff;
        }
        return sum_sq / pixels.size();
    }
    
    // Scale block to target size (for domain -> range)
    ImageBlock downsample(int target_width, int target_height) const {
        ImageBlock result(0, 0, target_width, target_height);
        
        float row_scale = static_cast<float>(height) / target_height;
        float col_scale = static_cast<float>(width) / target_width;
        
        for (int i = 0; i < target_height; ++i) {
            for (int j = 0; j < target_width; ++j) {
                float sum = 0.0f;
                int count = 0;
                
                int src_row_start = static_cast<int>(i * row_scale);
                int src_row_end = static_cast<int>((i + 1) * row_scale);
                int src_col_start = static_cast<int>(j * col_scale);
                int src_col_end = static_cast<int>((j + 1) * col_scale);
                
                for (int r = src_row_start; r < src_row_end && r < height; ++r) {
                    for (int c = src_col_start; c < src_col_end && c < width; ++c) {
                        sum += at(r, c);
                        count++;
                    }
                }
                
                result.at(i, j) = count > 0 ? sum / count : 0.0f;
            }
        }
        
        return result;
    }
};

struct AffineTransform {
    float scale;
    float offset;
    int rotation;  // 0, 90, 180, 270 degrees
    bool flip_h;
    bool flip_v;
    
    AffineTransform() 
        : scale(1.0f), offset(0.0f), rotation(0), flip_h(false), flip_v(false) {}
    
    ImageBlock apply(const ImageBlock& source) const;
    
private:
    static ImageBlock rotate(const ImageBlock& block, int degrees);
};

struct Mapping {
    int domain_x, domain_y;
    int range_x, range_y;
    AffineTransform transform;
    float error;
    
    Mapping() : domain_x(0), domain_y(0), range_x(0), range_y(0), error(0.0f) {}
};

struct CompressionParams {
    int range_size = 8;
    int domain_size = 16;
    int max_iterations = 10;
    float quality_threshold = 2.0f;
    int domain_step = 8;  // Step size for domain search
};

class Image {
public:
    Image() : width_(0), height_(0) {}
    Image(int w, int h) : width_(w), height_(h), data_(w * h, 0.0f) {}
    
    int width() const { return width_; }
    int height() const { return height_; }
    
    float& at(int row, int col) { return data_[row * width_ + col]; }
    const float& at(int row, int col) const { return data_[row * width_ + col]; }
    
    void fill(float value) { std::fill(data_.begin(), data_.end(), value); }
    
    ImageBlock extractBlock(int x, int y, int w, int h) const {
        ImageBlock block(x, y, w, h);
        for (int i = 0; i < h && y + i < height_; ++i) {
            for (int j = 0; j < w && x + j < width_; ++j) {
                block.at(i, j) = at(y + i, x + j);
            }
        }
        return block;
    }
    
    void pasteBlock(const ImageBlock& block, int x, int y) {
        for (int i = 0; i < block.height && y + i < height_; ++i) {
            for (int j = 0; j < block.width && x + j < width_; ++j) {
                at(y + i, x + j) = block.at(i, j);
            }
        }
    }
    
    std::vector<float>& data() { return data_; }
    const std::vector<float>& data() const { return data_; }

private:
    int width_, height_;
    std::vector<float> data_;
};

// Utility functions
inline float computeMSE(const ImageBlock& a, const ImageBlock& b) {
    if (a.pixels.size() != b.pixels.size()) return 1e9f;
    
    float sum = 0.0f;
    for (size_t i = 0; i < a.pixels.size(); ++i) {
        float diff = a.pixels[i] - b.pixels[i];
        sum += diff * diff;
    }
    return sum / a.pixels.size();
}

inline std::pair<float, float> computeOptimalScaleOffset(
    const ImageBlock& domain, 
    const ImageBlock& range
) {
    float domain_mean = domain.mean();
    float range_mean = range.mean();
    
    float numerator = 0.0f;
    float denominator = 0.0f;
    
    for (size_t i = 0; i < domain.pixels.size(); ++i) {
        float d = domain.pixels[i] - domain_mean;
        float r = range.pixels[i] - range_mean;
        numerator += d * r;
        denominator += d * d;
    }
    
    float scale = (denominator > 1e-6f) ? numerator / denominator : 0.0f;
    scale = std::clamp(scale, -1.0f, 1.0f);
    
    float offset = range_mean - scale * domain_mean;
    
    return {scale, offset};
}

}  // namespace fractal
