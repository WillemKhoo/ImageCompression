#pragma once

#include <vector>

using std::byte;

struct JpegRunLengthNode {
    unsigned int data;
    byte precedingZeros;
    byte bitSize;
};