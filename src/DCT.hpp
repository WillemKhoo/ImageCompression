#pragma once

#include "arrayImage.hpp"
#include "block.hpp"

using signed_byte = signed char;

#define DCT_BLOCK_SIZE 8

std::vector<ImageBlock<float>> encodeDCTVector(std::vector<ImageBlock<byte>> sourceBlocks);
std::vector<ImageBlock<byte>> decodeDCTVector(std::vector<ImageBlock<float>> sourceBlocks);

ImageBlock<float> encodeDCTCoefficients(ImageBlock<byte>& imageBlock);
ImageBlock<byte> decodeDCTCoefficients(ImageBlock<float>& coeffBlock);

ImageBlock<float> dct2D(ImageBlock<float>& input);
ImageBlock<float> invDct2D(ImageBlock<float>& input);

std::vector<float> discreteCosineTransform(std::vector<float> input);
std::vector<float> inverseDiscreteCosineTransform(std::vector<float> input);

void f_2dDCT8(float input[8][8]);
void f_2dIDCT8(float input[8][8]);

void f_DCT8(float* input);
void f_iDCT8(float* input);

float getNormalizingFactor(int num);