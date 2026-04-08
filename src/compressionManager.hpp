#pragma once

#include <memory>
#include <vector>

#include "../lib/bitmap_image.hpp"
#include "arrayImage.hpp"
#include "block.hpp"
#include "compressedImage.hpp"

struct CompressionSettings {
        unsigned int chrominanceSubsamplingFactor = 2;
        unsigned int quantizationQuality = 50;
};

bitmap_image compressImage(const bitmap_image& inputImage, const CompressionSettings& settings);

// Takes the size from luminance channel
Image<YCbCr> combineYCbCr(unsigned int width, unsigned int height, const Image<byte>& luminance, const Image<byte>& chromaBlue, const Image<byte>& chromaRed);

template <typename T>
Image<T> constructImage(std::vector<ImageBlock<T>> blocks, int blockSize, int width, int height) {
    Image<T> newImage(width, height);

    for (int i = 0; i < blocks.size(); i++) {
        ImageBlock<T> block = blocks[i];

        for (int y = 0; y < blockSize; y++) {
            for (int x = 0; x < blockSize; x++) {
                if (block.getStartX() + x >= width || block.getStartY() + y >= height) {
                    continue;
                }

                T pixel = block.getPixel(x, y);

                newImage.setPixel(block.getStartX() + x, block.getStartY() + y, pixel);
            }
        }
    }

    return newImage;
}

// DOES NOT INCLUDE 0 VALUED PIXELS
template <typename T>
std::vector<T> getVectorFromQuanBlocks(std::vector<ImageBlock<T>>& quanBlocks) {
    std::vector<T> pixels;
    for (ImageBlock<T> block : quanBlocks) {
        for (int y = 0; y < block.getBlockSize(); y++) {
            for (int x = 0; x < block.getBlockSize(); x++) {
                T pixel = block.getPixel(x, y);

                if (pixel != T(0)) {
                    pixels.push_back(block.getPixel(x, y));
                }
            }
        }
    }

    return pixels;
}

template <typename T>
std::vector<ImageBlock<T>> splitIntoBlocks(Image<T>& image, int blockSize) {
    // We're gonna break it down in a snake like pattern

    std::vector<ImageBlock<T>> splitBlocks;

    for (int y = 0; y < image.getHeight(); y += blockSize) {
        for (int x = 0; x < image.getWidth(); x += blockSize) {
            ImageBlock<T> block(image, x, y, blockSize);
            splitBlocks.push_back(block);
        }
    }

    return splitBlocks;
}

template <typename T>
std::vector<std::vector<T>> splitBlocksIntoVectors(const std::vector<ImageBlock<T>>& blocks) {
    std::vector<std::vector<T>> vectorBlocks;

    for (ImageBlock<T> block : blocks) {
        vectorBlocks.push_back(block.getZigZagVector());
    }

    return vectorBlocks;
}

template <typename T>
std::vector<ImageBlock<T>> constructBlocksFromVectors(const std::vector<std::vector<T>>& vectorBlocks, unsigned int numBlockX, unsigned int numBlockY, unsigned int blockSize) {
    std::vector<ImageBlock<T>> blocks;

    for (size_t i = 0; i < vectorBlocks.size(); i++) {
        unsigned int blockX = (i % numBlockX) * blockSize;
        unsigned int blockY = (i / numBlockX) * blockSize;

        std::vector<T> vectorBlock = vectorBlocks[i];

        ImageBlock<T> block = ImageBlock<T>::createBlockFromZigZag(vectorBlock, blockX, blockY, blockSize);

        blocks.push_back(block);
    }

    return blocks;
}

template <typename T>
std::vector<T> splitIntoDataStream(std::vector<ImageBlock<T>>& blocks) {
    std::vector<T> stream;

    for (ImageBlock<T> block : blocks) {
        for (T data : block.getZigZagVector()) {
            stream.push_back(data);
        }
    }

    return stream;
}

template <typename T>
std::vector<ImageBlock<T>> constructFromRawData(std::vector<T>& dataStream, unsigned int numBlockX, unsigned int numBlockY, std::size_t blockSize) {
    std::vector<ImageBlock<T>> blocks;

    if (dataStream.size() % blockSize != 0) {
        std::cout << "Size of vector does not fit into blocks" << std::endl;
        return blocks;
    }

    for (std::size_t i = 0; (i * blockSize * blockSize) < dataStream.size(); i++) {
        int startX = (i % numBlockX) * blockSize;
        int startY = (i / numBlockX) * blockSize;

        std::vector<T> zigZagBlock;

        for (std::size_t j = 0; j < blockSize * blockSize; j++) {
            zigZagBlock.push_back(dataStream[i * blockSize * blockSize + j]);
        }

        blocks.push_back(ImageBlock<T>::createBlockFromZigZag(zigZagBlock, startX, startY, blockSize));
    }

    return blocks;
}