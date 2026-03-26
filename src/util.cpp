#include "util.hpp"

float f_average(std::vector<float> values) {
    float sum = 0;

    for (int i = 0; i < values.size(); i++) {
        sum += values[i];
    }

    return sum / values.size();
}

byte b_average(const std::vector<byte>& values) {
    int sum = 0;

    for (int i = 0; i < values.size(); i++) {
        sum += (int)values[i];
    }

    return (byte)(sum / values.size());
}