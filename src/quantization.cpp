#include "quantization.hpp"

#define DCT_BLOCK_SIZE 8

static int qt[8][8] = {
    {16, 11, 10, 16, 24, 40, 51, 61},
    {12, 12, 14, 19, 26, 58, 60, 55},
    {14, 13, 16, 24, 40, 57, 69, 56},
    {14, 17, 22, 29, 51, 87, 80, 62},
    {18, 22, 37, 56, 68, 109, 103, 77},
    {24, 35, 55, 64, 81, 104, 113, 92},
    {49, 64, 78, 87, 103, 121, 120, 101},
    {72, 92, 95, 98, 112, 100, 103, 99}};

std::vector<ImageBlock<short>> encodeQuantizationVector(std::vector<ImageBlock<float>> coeffBlocks, int quality, int* firstQuanDC, bool* isByte) {
    std::vector<ImageBlock<short>> encodedBlocks;

    bool storeBytes = true;
    bool first = true;

    int previousDC = *firstQuanDC;

    for (ImageBlock<float> block : coeffBlocks) {
        encodedBlocks.push_back(encodeQuantization(block, quality, &previousDC, isByte));

        if (first) {
            *firstQuanDC = previousDC;
        }

        first = false;

        if (storeBytes && !*isByte) {
            storeBytes = false;
        }
    }

    *isByte = storeBytes;

    return encodedBlocks;
}

std::vector<ImageBlock<float>> decodeQuantizationVector(std::vector<ImageBlock<short>> quantBlock, int quality, int firstQuanDC) {
    std::vector<ImageBlock<float>> decodedBlocks;

    int previousDC = firstQuanDC;

    for (ImageBlock<short> block : quantBlock) {
        decodedBlocks.push_back(decodeQuantization(block, quality, &previousDC));
    }

    return decodedBlocks;
}

/**
 * Input:
 *   int* dc : where starting dc will be output
 */
ImageBlock<short> encodeQuantization(ImageBlock<float>& coeffBlock, int quality, int* dc, bool* isByte) {
    if (coeffBlock.getBlockSize() != DCT_BLOCK_SIZE) {
        std::cout << "ERROR: Block size is not equal to " << DCT_BLOCK_SIZE << std::endl;
        return ImageBlock<short>(0, 0, 0);
    }

    *isByte = true;

    ImageBlock<short> quantized(coeffBlock.getStartX(), coeffBlock.getStartY(), DCT_BLOCK_SIZE);

    for (int y = 0; y < DCT_BLOCK_SIZE; y++) {
        for (int x = 0; x < DCT_BLOCK_SIZE; x++) {
            float pixel = coeffBlock.getPixel(x, y);
            int qValue = getQuantizationMatrixValue(x, y, quality);
            float quantizedValue = pixel / (float)qValue;
            quantizedValue = std::roundf(quantizedValue);

            float diff = *dc - quantizedValue;

            if (x == 0 && y == 0 && coeffBlock.isStartBlock()) {
                quantized.setPixel(x, y, (short)0);
                *dc = (short)quantizedValue;
            } else if (x == 0 && y == 0) {
                quantized.setPixel(x, y, (short)diff);
                *dc = (short)quantizedValue;
            } else {
                quantized.setPixel(x, y, (short)quantizedValue);
            }

            if (quantized.getPixel(x, y) > 127 || quantized.getPixel(x, y) < -128) {
                *isByte = false;
            }
        }
    }

    return quantized;
}

/**
 * Input:
 *   int* dc : the previous block's dc value
 *
 *   dc will be changed to the the current block's dc value
 */
ImageBlock<float> decodeQuantization(ImageBlock<short> quantBlock, int quality, int* dc) {
    if (quantBlock.getBlockSize() != DCT_BLOCK_SIZE) {
        std::cout << "ERROR: Block size is not equal to " << DCT_BLOCK_SIZE << std::endl;
        return ImageBlock<float>(0, 0, 0);
    }

    ImageBlock<float> decoded(quantBlock.getStartX(), quantBlock.getStartY(), DCT_BLOCK_SIZE);

    for (int y = 0; y < DCT_BLOCK_SIZE; y++) {
        for (int x = 0; x < DCT_BLOCK_SIZE; x++) {
            short pixel = quantBlock.getPixel(x, y);

            float decodedPixel;

            if (x == 0 && y == 0 && quantBlock.getStartX() == 0 && quantBlock.getStartY() == 0) {
                decodedPixel = *dc * getQuantizationMatrixValue(x, y, quality);
            } else if (x == 0 && y == 0) {
                decodedPixel = (*dc - (int)pixel) * getQuantizationMatrixValue(x, y, quality);
                *dc = (*dc - (int)pixel);
            } else {
                decodedPixel = (int)pixel * getQuantizationMatrixValue(x, y, quality);
            }

            decoded.setPixel(x, y, decodedPixel);
        }
    }

    return decoded;
}

int getQuantizationMatrixValue(int x, int y, int quality) {
    if (x >= DCT_BLOCK_SIZE || y >= DCT_BLOCK_SIZE) {
        std::cout << "Index out of bounds" << std::endl;
        return 0;
    }

    if (quality > 100 || quality <= 0) {
        std::cout << "Quality out of range" << std::endl;
        return 0;
    }

    float S = 0;

    if (quality < 50) {
        S = 5000.0f / quality;
    } else {
        S = 200.0f - 2.0f * quality;
    }

    int value = std::floorf((S * qt[y][x] + 50) / 100);

    return max<int>(value, 1);
}