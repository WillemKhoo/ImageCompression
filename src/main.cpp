#include <string.h>

#include <cstdlib>
#include <iomanip>

#include "../lib/bitmap_image.hpp"
#include "DCT.hpp"
#include "arrayImage.hpp"
#include "bitIO.hpp"
#include "colorConversions.hpp"
#include "compressionManager.hpp"
#include "huffmanCode.hpp"
#include "runLength.hpp"

int main(int argc, char* argv[]) {
    // If there is no image argument given
    if (argc < 2) {
        std::cout << "Please input a filepath to a bmp image" << std::endl;
        return 1;
    }

    // If there is no image argument given
    if (argc != 3) {
        std::cout << "Please input the quality of compression" << std::endl;
        return 1;
    }

    // Loading in image, if load fails error out
    bitmap_image image(argv[1]);

    if (!image) {
        std::cout << "Failed to load image" << std::endl;
        return 1;
    }

    // Compression settings
    CompressionSettings defaultSettings;
    defaultSettings.chrominanceSubsamplingFactor = 2;
    defaultSettings.quantizationQuality = atoi(argv[2]);

    if (defaultSettings.quantizationQuality > 100 || defaultSettings.quantizationQuality < 1) {
        std::cout << "Quality out of range" << std::endl;
        return 1;
    }

    //std::vector<int> vec = {0, 1, 1, 1, 2, 2, 3, 3, 3, 3, 3, 3, 4, 4, 5, 5, 5};

    //HuffmanTree tree(vec);

    //tree.getSymbolMapping();

    //ImageBlock<int> thing(0, 0, 8);

    //int count = 0;

    //for (int y = 0; y < 8; y++) {
    //    for (int x = 0; x < 8; x++) {
    //        thing.setPixel(x, y, count);

    //        count++;
    //    }
    //}

    //ImageBlock<int> reconstructed = ImageBlock<int>::createBlockFromZigZag(thing.getZigZagVector(), 0, 0, 8);

    //for (int i : thing.getZigZagVector()) {
    //    std::cout << i << " ";
    //}
    //std::cout << std::endl;

    //for (int y = 0; y < 8; y++) {
    //    for (int x = 0; x < 8; x++) {
    //        std::cout << std::setw(5);
    //        std::cout << reconstructed.getPixel(x, y) << " ";
    //    }

    //    std::cout << "\n";
    //}

    //std::cout << std::endl;

    // Creating in converted image
    bitmap_image compressed = compressImage(image, defaultSettings);

    compressed.save_image("output.bmp");

    return 0;
}