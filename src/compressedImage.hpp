#pragma once
#include <array>
#include <string>

#include "arrayImage.hpp"
#include "huffmanCode.hpp"

class CompressedImage {
    public:
        CompressedImage() = default;
        ~CompressedImage();

        bool writeToFile(std::string filepath);
        size_t getFileSize();

    private:
        // Pointers to arrays of channels on the heap
        byte* luminance;
        byte* chromaBlue;
        byte* chromaRed;
        unsigned int width, height;
};