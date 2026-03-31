#pragma once

#include "../lib/bitmap_image.hpp"
#include <vector>

struct YCbCr {
    float y = 0;
    float Cb = 0;
    float Cr = 0;
};

rgb_t colorToGrayscale(rgb_t color);
YCbCr rgbToYCbCr(rgb_t color);
rgb_t YCbCrToRgb(const YCbCr& color);