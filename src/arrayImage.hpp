#pragma once
#include <stdlib.h>

#include <initializer_list>
#include <vector>

#include "../lib/bitmap_image.hpp"
#include "colorConversions.hpp"
#include "util.hpp"

enum ScalingType {
    NEAREST = 0,
    LINEAR = 1
};

template <typename T>
class Image {
    public:
        Image() = default;

        Image(const Image<T>& toCopy) {
            this->width = toCopy.width;
            this->height = toCopy.height;

            this->paddingBottom = toCopy.paddingBottom;
            this->paddingRight = toCopy.paddingRight;

            this->pixelCount = this->width * this->height;

            // Allocating the array size on the heap
            this->pixels = new T[width * height];

            for (int i = 0; i < this->pixelCount; i++) {
                this->pixels[i] = toCopy.pixels[i];
            }
        }

        Image(const bitmap_image& inputImage, T (*toInputType)(rgb_t)) {
            this->width = inputImage.width();
            this->height = inputImage.height();

            // Padding, by default, is set to 0
            this->paddingBottom = 0;
            this->paddingRight = 0;

            this->pixelCount = this->width * this->height;

            // Allocating the array size on the heap
            pixels = new T[width * height];

            this->convertFromBitmap(inputImage, toInputType);
        }

        Image(unsigned int width, unsigned int height) {
            this->width = width;
            this->height = height;

            // Padding, by default, is set to 0
            this->paddingBottom = 0;
            this->paddingRight = 0;

            this->pixelCount = width * height;

            // Allocating the array size on the heap
            pixels = new T[width * height];
        }

        ~Image() {
            // Freeing the array on the heap
            delete[] pixels;
        }

        Image<T> downscale(unsigned int factor, ScalingType type, T (*averageFunc)(const std::vector<T>& values)) {
            // Getting padding (if any) with downscaled image
            // After an image is downscaled, this is how much extra pixels are lost in each direction
            unsigned int downPaddingRight = factor - (width % factor);
            unsigned int downPaddingBottom = factor - (height % factor);

            if (downPaddingRight == factor) {
                downPaddingRight = 0;
            }
            if (downPaddingBottom == factor) {
                downPaddingBottom = 0;
            }

            int downWidth = width / factor + min<int>(downPaddingRight, 1);
            int downHeight = height / factor + min<int>(downPaddingBottom, 1);

            Image<T> downscaled(downWidth, downHeight);

            std::vector<T> samplesToCheck;

            // Switching between type of downscaling
            switch (type) {
                case NEAREST:
                    for (int y = 0; y < downHeight; y++) {
                        for (int x = 0; x < downWidth; x++) {
                            downscaled.setPixel(x, y, this->getPixel(x * factor, y * factor));
                        }
                    }
                    break;
                case LINEAR:
                    for (int y = 0; y < downHeight; y++) {
                        for (int x = 0; x < downWidth; x++) {
                            for (int sampleY = 0; sampleY < factor; sampleY++) {
                                for (int sampleX = 0; sampleX < factor; sampleX++) {
                                    int xCheck = x * factor + sampleX;
                                    int yCheck = y * factor + sampleY;

                                    if (xCheck >= width || yCheck >= height) {
                                        continue;
                                    }

                                    T pixel = this->getPixel(xCheck, yCheck);

                                    samplesToCheck.push_back(pixel);
                                }
                            }

                            T average = averageFunc(samplesToCheck);

                            samplesToCheck.clear();

                            downscaled.setPixel(x, y, average);
                        }
                    }
                    break;
                default:
                    break;
            }

            downscaled.paddingRight = downPaddingRight;
            downscaled.paddingBottom = downPaddingBottom;

            return downscaled;
        }

        Image<T> upscale(unsigned int factor, ScalingType type) {
            int upWidth = width * factor - paddingRight;
            int upHeight = height * factor - paddingBottom;

            Image<T> upscaled(upWidth, upHeight);

            for (int y = 0; y < upHeight; y++) {
                for (int x = 0; x < upWidth; x++) {
                    upscaled.setPixel(x, y, this->getPixel(x / factor, y / factor));
                }
            }

            return upscaled;
        }

        /*
        Input:
        Function pointer to convert from input type to rgb_t

        Return:
        bitmap_image with all pixels converted
        */
        bitmap_image convertToBitmap(rgb_t (*toRgbFuncPtr)(const T&)) const {
            bitmap_image newImage(width, height);

            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    rgb_t color = toRgbFuncPtr(getPixel(x, y));

                    newImage.set_pixel(x, y, color);
                }
            }

            return newImage;
        }

        T getPixel(unsigned int x, unsigned int y) const {
            return pixels[getIndex(x, y)];
        }

        T getPixel(unsigned int index) const {
            if (index >= pixelCount) {
                std::cout << "get: index out of bounds at index " << index << std::endl;

                return pixels[0];
            }

            return pixels[index];
        }

        void setPixel(unsigned int x, unsigned int y, T toSet) const {
            pixels[getIndex(x, y)] = toSet;
        }

        void setPixel(unsigned int index, T toSet) const {
            if (index >= pixelCount) {
                std::cout << "set: index out of bounds at index " << index << std::endl;

                return;
            }

            pixels[index] = toSet;
        }

        unsigned int getPixelCount() const {
            return pixelCount;
        }

        unsigned int getWidth() const {
            return width;
        }

        unsigned int getHeight() const {
            return height;
        }

        size_t getMemorySize() const {
            return sizeof(this) + sizeof(T) * pixelCount;
        }

        T* getPixels() const {
            return pixels;
        }

        std::vector<byte> getPixelsBytesVector() const {
            std::vector<byte> toReturn;
            
            if (!std::is_convertible<T, byte>::value) {
                std::cout << "Unconvertible to bytes" << std::endl;

                return toReturn;
            }

            for (int i = 0; i < pixelCount; i++) {
                toReturn.push_back((byte)pixels[i]);
            }

            return toReturn;
        }

    private:
        unsigned int width, height;
        unsigned int paddingRight, paddingBottom;
        unsigned int pixelCount;
        T* pixels;

        /*
        Input:
        Bitmap image to be converted
        Function pointer to convert from rgb_t to input type

        Note:
        Should only be used on same sized images
        */
        void convertFromBitmap(bitmap_image image, T (*toInputType)(rgb_t)) {
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    T value = toInputType(image.get_pixel(x, y));

                    this->setPixel(x, y, value);
                }
            }
        }

        int getIndex(unsigned int x, unsigned int y) const {
            if (x >= width || y >= height) {
                std::cout << "getIndex: index out of bounds at " << x << "," << y << std::endl;

                return 0;
            }

            return y * width + x;
        }
};