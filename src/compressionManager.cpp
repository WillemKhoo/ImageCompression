#include "compressionManager.hpp"

#include <bitset>
#include <iomanip>

#include "DCT.hpp"
#include "block.hpp"
#include "colorConversions.hpp"
#include "huffman.hpp"
#include "quantization.hpp"
#include "runLength.hpp"

bitmap_image compressImage(const bitmap_image& inputImage, const CompressionSettings& settings) {
    unsigned int width = inputImage.width();
    unsigned int height = inputImage.height();

    // Seperating out the different YCbCr values
    Image<byte> chromaRed(inputImage,
                          [](rgb_t color) { return (byte)rgbToYCbCr(color).Cr; });

    Image<byte> chromaBlue(inputImage,
                           [](rgb_t color) { return (byte)rgbToYCbCr(color).Cb; });

    Image<byte> luminance(inputImage,
                          [](rgb_t color) { return (byte)rgbToYCbCr(color).y; });

    int factor = settings.chrominanceSubsamplingFactor;

    Image<byte> chromaBlueDown = chromaBlue.downscale(factor, LINEAR, b_average);
    Image<byte> chromaRedDown = chromaRed.downscale(factor, LINEAR, b_average);

    int blockSize = DCT_BLOCK_SIZE;

    std::vector<ImageBlock<byte>> luminanceBlocks = splitIntoBlocks<byte>(luminance, blockSize);
    std::vector<ImageBlock<byte>> chromaBlueBlocks = splitIntoBlocks<byte>(chromaBlueDown, blockSize);
    std::vector<ImageBlock<byte>> chromaRedBlocks = splitIntoBlocks<byte>(chromaRedDown, blockSize);

    int quality = settings.quantizationQuality;

    std::vector<ImageBlock<byte>> luminanceBlocksChanged;
    std::vector<ImageBlock<byte>> chromaRedBlocksChanged;
    std::vector<ImageBlock<byte>> chromaBlueBlocksChanged;

    bool oneByte = true;

    {
        int dc = 0;
        bool isByte = true;

        std::vector<ImageBlock<float>> dct = encodeDCTVector(luminanceBlocks);
        std::vector<ImageBlock<short>> quan = encodeQuantizationVector(dct, quality, &dc, &isByte);

        std::vector<short> allQuan = getVectorFromQuanBlocks(quan);
        auto table = getBitLengths(getFreqTable(allQuan), 16);
        auto bitRepresentations = getBitRepresentations(table);

        for (unsigned int i = 0; i < bitRepresentations.size(); i++) {
            auto sizePair = table[i];
            auto pair = bitRepresentations[i];

            std::cout << std::setw(5);
            std::cout << pair.data << ",";
            std::cout << std::setw(5);
            std::cout << sizePair.bitSize << ",";
            std::cout << std::bitset<16>(pair.bitRepresentation) << "\n";
        }

        std::vector<std::vector<short>> blockVectors = splitBlocksIntoVectors(quan);
        std::vector<ImageBlock<short>> blocks = constructBlocksFromVectors(blockVectors, 240, 135, 8);

        std::vector<ImageBlock<float>> decodeDct = decodeQuantizationVector(blocks, quality, dc);
        std::vector<ImageBlock<byte>> transformed = decodeDCTVector(decodeDct);

        if (!isByte) {
            oneByte = false;
        }

        luminanceBlocksChanged = transformed;
    }

    {
        int dc = 0;
        bool isByte = true;

        std::vector<ImageBlock<float>> dct = encodeDCTVector(chromaBlueBlocks);
        std::vector<ImageBlock<short>> quan = encodeQuantizationVector(dct, quality, &dc, &isByte);
        std::vector<ImageBlock<float>> decodeDct = decodeQuantizationVector(quan, quality, dc);
        std::vector<ImageBlock<byte>> transformed = decodeDCTVector(decodeDct);

        if (!isByte) {
            oneByte = false;
        }

        chromaBlueBlocksChanged = transformed;
    }

    {
        int dc = 0;
        bool isByte = true;

        std::vector<ImageBlock<float>> dct = encodeDCTVector(chromaRedBlocks);
        std::vector<ImageBlock<short>> quan = encodeQuantizationVector(dct, quality, &dc, &isByte);
        std::vector<ImageBlock<float>> decodeDct = decodeQuantizationVector(quan, quality, dc);
        std::vector<ImageBlock<byte>> transformed = decodeDCTVector(decodeDct);

        if (!isByte) {
            oneByte = false;
        }

        chromaRedBlocksChanged = transformed;
    }

    std::cout << oneByte << " - Can it be stored as bytes?" << std::endl;

    Image<byte> lumCompress = constructImage<byte>(luminanceBlocksChanged, blockSize, luminance.getWidth(), luminance.getHeight());
    Image<byte> chBCompress = constructImage<byte>(chromaBlueBlocksChanged, blockSize, chromaBlueDown.getWidth(), chromaBlueDown.getHeight());
    Image<byte> chRCompress = constructImage<byte>(chromaRedBlocksChanged, blockSize, chromaRedDown.getWidth(), chromaRedDown.getHeight());

    Image<byte> chBUp = chBCompress.upscale(factor, NEAREST);
    Image<byte> chRUp = chRCompress.upscale(factor, NEAREST);

    Image<YCbCr> combined = combineYCbCr(width, height, lumCompress, chBUp, chRUp);

    return combined.convertToBitmap(&YCbCrToRgb);
}

Image<YCbCr> combineYCbCr(unsigned int width, unsigned int height, const Image<byte>& luminance, const Image<byte>& chromaBlue, const Image<byte>& chromaRed) {
    Image<YCbCr> newImage(width, height);

    for (std::size_t y = 0; y < height; y++) {
        for (std::size_t x = 0; x < width; x++) {
            YCbCr combined;

            combined.y = (float)luminance.getPixel(x, y);
            combined.Cr = (float)chromaRed.getPixel(x, y);
            combined.Cb = (float)chromaBlue.getPixel(x, y);

            newImage.setPixel(x, y, combined);
        }
    }

    return newImage;
}