#include "colorConversions.hpp"
#include "util.hpp"

rgb_t colorToGrayscale(rgb_t color) {
    int sum = color.blue + color.green + color.red;
    int avg = sum / 3;

    rgb_t grayscaleColor = make_colour(avg, avg, avg);

    return grayscaleColor;
}

YCbCr rgbToYCbCr(rgb_t color) {
    YCbCr output;

    output.y  =   0 + (0.299    * color.red) + (0.587    * color.green) + (0.114    * color.blue);
    output.Cb = 128 - (0.168736 * color.red) - (0.331264 * color.green) + (0.5      * color.blue);
    output.Cr = 128 + (0.5      * color.red) - (0.418688 * color.green) - (0.081312 * color.blue);

    output.y = std::roundf(output.y);
    output.Cb = std::roundf(output.Cb);
    output.Cr = std::roundf(output.Cr);

    return output;
}

rgb_t YCbCrToRgb(const YCbCr& color) {
    int red   = color.y                               + 1.402    * (color.Cr - 128);
    int green = color.y - 0.344136 * (color.Cb - 128) - 0.714136 * (color.Cr - 128);
    int blue  = color.y + 1.772    * (color.Cb - 128);
    
    red = keepInRange<int>(red, 0, 255);
    green = keepInRange<int>(green, 0, 255);
    blue = keepInRange<int>(blue, 0, 255);

    return make_colour(red, green, blue);
}