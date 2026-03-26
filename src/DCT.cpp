#include "DCT.hpp"

#include <cmath>
#include <iostream>

#include "quantization.hpp"
#include "util.hpp"

constexpr auto PI = 3.14159265359;

#define BYTE_MIDWAY 128

std::vector<ImageBlock<float>> encodeDCTVector(std::vector<ImageBlock<byte>> sourceBlocks) {
    std::vector<ImageBlock<float>> encodedBlocks;

    for (ImageBlock<byte> block : sourceBlocks) {
        encodedBlocks.push_back(encodeDCTCoefficients(block));
    }

    return encodedBlocks;
}

std::vector<ImageBlock<byte>> decodeDCTVector(std::vector<ImageBlock<float>> sourceBlocks) {
    std::vector<ImageBlock<byte>> decodedBlocks;

    for (ImageBlock<float> block : sourceBlocks) {
        decodedBlocks.push_back(decodeDCTCoefficients(block));
    }

    return decodedBlocks;
}

ImageBlock<float> encodeDCTCoefficients(ImageBlock<byte>& imageBlock) {
    if (imageBlock.getBlockSize() != DCT_BLOCK_SIZE) {
        std::cout << "ERROR: Block size is not equal to " << DCT_BLOCK_SIZE << std::endl;
        return ImageBlock<float>(0, 0, 0);
    }

    ImageBlock<float> transformedBlock(imageBlock.getStartX(), imageBlock.getStartY(), DCT_BLOCK_SIZE);

    for (int y = 0; y < DCT_BLOCK_SIZE; y++) {
        for (int x = 0; x < DCT_BLOCK_SIZE; x++) {
            transformedBlock.setPixel(x, y, (float)imageBlock.getPixel(x, y));
        }
    }

    return dct2D(transformedBlock);
}

ImageBlock<byte> decodeDCTCoefficients(ImageBlock<float>& coeffBlock) {
    if (coeffBlock.getBlockSize() != DCT_BLOCK_SIZE) {
        std::cout << "ERROR: Block size is not equal to " << DCT_BLOCK_SIZE << std::endl;
        return ImageBlock<byte>(0, 0, 0);
    }

    ImageBlock<float> decodedBlock = invDct2D(coeffBlock);
    ImageBlock<byte> convertedBlock(coeffBlock.getStartX(), coeffBlock.getStartY(), DCT_BLOCK_SIZE);

    for (int y = 0; y < DCT_BLOCK_SIZE; y++) {
        for (int x = 0; x < DCT_BLOCK_SIZE; x++) {
            float toStore = std::roundf(decodedBlock.getPixel(x, y));
            toStore = keepInRange<float>(toStore, 0, 255);

            convertedBlock.setPixel(x, y, (byte)toStore);
        }
    }

    return convertedBlock;
}

ImageBlock<float> dct2D(ImageBlock<float>& input) {
    if (input.getBlockSize() != 8) {
        std::cout << "Size not equal to 8" << std::endl;
        return input;
    }
    
    ImageBlock<float> transformed = input;
    float matrix[8][8] = {0};

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            matrix[y][x] = input.getPixel(x, y);
        }
    }

    f_2dDCT8(matrix);

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            transformed.setPixel(x, y, matrix[y][x]);
        }
    }

    return transformed;
}

ImageBlock<float> invDct2D(ImageBlock<float>& input) {
    if (input.getBlockSize() != 8) {
        std::cout << "Size not equal to 8" << std::endl;
        return input;
    }

    ImageBlock<float> inversed = input;
    float matrix[8][8] = {0};

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            matrix[y][x] = input.getPixel(x, y);
        }
    }

    f_2dIDCT8(matrix);

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            inversed.setPixel(x, y, matrix[y][x]);
        }
    }

    return inversed;
}

std::vector<float> discreteCosineTransform(std::vector<float> input) {
    std::vector<float> toReturn;
    toReturn.reserve(input.size());

    int N = input.size();
    double factor = PI / N;

    for (int k = 0; k < N; k++) {
        float sum = 0;

        for (int n = 0; n < N; n++) {
            sum += input[n] * std::cosf(factor * (n + 0.5) * k);
        }

        sum *= 0.5 * getNormalizingFactor(k);

        toReturn.push_back(sum);
    }

    return toReturn;
}

std::vector<float> inverseDiscreteCosineTransform(std::vector<float> input) {
    std::vector<float> toReturn;
    toReturn.reserve(input.size());

    int N = input.size();
    double factor = PI / N;

    for (int k = 0; k < N; k++) {
        float sum = sqrt(0.5) * input[0];

        for (int n = 1; n < N; n++) {
            sum += input[n] * std::cosf(factor * (k + 0.5) * n);
        }

        sum *= (4.0 / N);

        toReturn.push_back(sum);
    }

    return toReturn;
}

float getNormalizingFactor(int num) {
    if (num == 0) {
        return 1.0 / sqrtf(2);
    } else {
        return 1;
    }
}

void f_2dDCT8(float input[8][8]) {
    for (int i = 0; i < 8; i++) {
        f_DCT8(input[i]);
    }

    transposeSquareMatrix<float, 8>(input);

    for (int i = 0; i < 8; i++) {
        f_DCT8(input[i]);
    }

    transposeSquareMatrix<float, 8>(input);
}

void f_2dIDCT8(float input[8][8]) {
    for (int i = 0; i < 8; i++) {
        f_iDCT8(input[i]);
    }

    transposeSquareMatrix<float, 8>(input);

    for (int i = 0; i < 8; i++) {
        f_iDCT8(input[i]);
    }

    transposeSquareMatrix<float, 8>(input);
}

static const double S[] = {
    0.353553390593273762200422,
    0.254897789552079584470970,
    0.270598050073098492199862,
    0.300672443467522640271861,
    0.353553390593273762200422,
    0.449988111568207852319255,
    0.653281482438188263928322,
    1.281457723870753089398043,
};

static const double A[] = {
    NAN,
    0.707106781186547524400844,
    0.541196100146196984399723,
    0.707106781186547524400844,
    1.306562964876376527856643,
    0.382683432365089771728460,
};

void f_DCT8(float* input) {
    float s10 = input[0] + input[7];
    float s11 = input[1] + input[6];
    float s12 = input[2] + input[5];
    float s13 = input[3] + input[4];
    float s14 = input[3] - input[4];
    float s15 = input[2] - input[5];
    float s16 = input[1] - input[6];
    float s17 = input[0] - input[7];

    float s20 = s10 + s13;
    float s21 = s11 + s12;
    float s22 = s11 - s12;
    float s23 = s10 - s13;
    float s24 = 0 - s14 - s15;
    float s25 = s15 + s16;
    float s26 = s16 + s17;

    float s30 = s20 + s21;
    float s31 = s20 - s21;
    float s32 = s22 + s23;

    float add1 = (s24 + s26) * A[5];

    float s42 = s32 * A[1];
    float s44 = 0 - s24 * A[2] - add1;
    float s45 = s25 * A[3];
    float s46 = s26 * A[4] - add1;

    float s52 = s42 + s23;
    float s53 = s23 - s42;
    float s55 = s45 + s17;
    float s57 = s17 - s45;

    float s64 = s44 + s57;
    float s65 = s55 + s46;
    float s66 = s55 - s46;
    float s67 = s57 - s44;

    input[0] = s30 * S[0];
    input[1] = s65 * S[1];
    input[2] = s52 * S[2];
    input[3] = s67 * S[3];
    input[4] = s31 * S[4];
    input[5] = s64 * S[5];
    input[6] = s53 * S[6];
    input[7] = s66 * S[7];
}

void f_iDCT8(float* input) {
    const float s30 = input[0] / S[0];
    const float s65 = input[1] / S[1];
    const float s52 = input[2] / S[2];
    const float s67 = input[3] / S[3];
    const float s31 = input[4] / S[4];
    const float s64 = input[5] / S[5];
    const float s53 = input[6] / S[6];
    const float s66 = input[7] / S[7];

    const float v19 = (s64 - s67) / 2;
    const float v20 = (s65 - s66) / 2;
    const float v23 = (s65 + s66) / 2;
    const float v24 = (s64 + s67) / 2;

    const float v7 = (v23 + v24) / 2;
    const float v11 = (s52 + s53) / 2;
    const float v13 = (v23 - v24) / 2;
    const float v17 = (s52 - s53) / 2;

    const float v8 = (s30 + s31) / 2;
    const float v9 = (s30 - s31) / 2;

    const float v18 = (v19 - v20) * A[5];
    const float v12 = (v19 * A[4] - v18) / (A[2] * A[5] - A[2] * A[4] - A[4] * A[5]);
    const float v14 = (v18 - v20 * A[2]) / (A[2] * A[5] - A[2] * A[4] - A[4] * A[5]);

    const float v6 = v14 - v7;
    const float v5 = v13 / A[3] - v6;
    const float v4 = -v5 - v12;
    const float v10 = v17 / A[1] - v11;

    const float v0 = (v8 + v11) / 2;
    const float v1 = (v9 + v10) / 2;
    const float v2 = (v9 - v10) / 2;
    const float v3 = (v8 - v11) / 2;

    input[0] = (v0 + v7) / 2;
    input[1] = (v1 + v6) / 2;
    input[2] = (v2 + v5) / 2;
    input[3] = (v3 + v4) / 2;
    input[4] = (v3 - v4) / 2;
    input[5] = (v2 - v5) / 2;
    input[6] = (v1 - v6) / 2;
    input[7] = (v0 - v7) / 2;
}