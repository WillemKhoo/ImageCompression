#pragma once

#include <chrono>
#include <cstddef>
#include <unordered_map>
#include <vector>

using std::byte;

#define TIME_FUNCTION(X)                                                            \
    do {                                                                            \
        auto start = std::chrono::high_resolution_clock::now();                     \
                                                                                    \
        X;                                                                          \
                                                                                    \
        auto end = std::chrono::high_resolution_clock::now();                       \
        std::chrono::duration<double, std::milli> elapsed_time{end - start};        \
                                                                                    \
        std::cout << "Time for command: " << #X << std::endl;                       \
        std::cout << "Elapsed time: " << elapsed_time.count() << "ms" << std::endl; \
    } while (0)

// Only takes types that are numbers
template <typename T>
T keepInRange(T input, T start, T end) {
    if (input > end) {
        return end;
    }
    if (input < start) {
        return start;
    }

    return input;
}

// Only takes types that are numbers
template <typename T>
T min(T val1, T val2) {
    if (val1 > val2) {
        return val2;
    } else {
        return val1;
    }
}

// Only takes types that are numbers
template <typename T>
T max(T val1, T val2) {
    if (val1 < val2) {
        return val2;
    } else {
        return val1;
    }
}

float f_average(std::vector<float> values);
byte b_average(const std::vector<byte>& values);

template <typename Input, typename Output>
void castArray(Input* fromArray, Output* toArray, unsigned int size) {
    for (int i = 0; i < size; i++) {
        toArray[i] = (Output)fromArray[i];
    }
}

template <typename T, size_t size>
void transposeSquareMatrix(T input[size][size]) {
    for (size_t y = 0; y < size; y++) {
        for (size_t x = y + 1; x < size; x++) {
            T temp = input[x][y];
            input[x][y] = input[y][x];
            input[y][x] = temp;
        }
    }
}