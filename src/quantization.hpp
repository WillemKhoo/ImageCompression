#pragma once

#include "block.hpp"

std::vector<ImageBlock<short>> encodeQuantizationVector(std::vector<ImageBlock<float>> coeffBlocks, int quality, int* firstQuanDC, bool* isByte);
std::vector<ImageBlock<float>> decodeQuantizationVector(std::vector<ImageBlock<short>> quantBlock, int quality, int firstQuanDC);

ImageBlock<short> encodeQuantization(ImageBlock<float>& coeffBlock, int quality, int* dc, bool* isByte);
ImageBlock<float> decodeQuantization(ImageBlock<short> quantBlock, int quality, int* dc);

int getQuantizationMatrixValue(int x, int y, int quality);