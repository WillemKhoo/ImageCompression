#pragma once

#include "../lib/bitmap_image.hpp"
#include <vector>

struct YCbCr {
    float y;
    float Cb;
    float Cr;
};

rgb_t colorToGrayscale(rgb_t color);
YCbCr rgbToYCbCr(rgb_t color);
rgb_t YCbCrToRgb(YCbCr color);