#pragma once

#include <vector>

#include "huffmanCode.hpp"

using std::byte;

struct JpegRunLengthNode {
    unsigned int data;
    byte precedingZeros;
    byte bitSize;
};

// Custom version of run length encoding only for jpeg
template <typename T>
std::vector<JpegRunLengthNode> jpegRunLengthEncode(std::vector<T> sourceVector, HuffmanTree<T> tree) {

}