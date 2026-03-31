#pragma once

#include <fstream>
#include <iostream>
#include <vector>

using std::byte;

class BitReader {
    public:
        BitReader() = default;
        BitReader(const std::string& filepath);
        BitReader(const std::vector<byte>& bytes, int totalBits);
        BitReader(const byte* byteArray, int totalBits);
        ~BitReader();

        bool nextBit();
        bool isNext() const;
        unsigned int remainingBits() const;

        // Max 32 bits to be read
        unsigned long long nextBits(unsigned int numBits);
        void reset();

    private:
        unsigned int totalBits;
        unsigned int bitsRead;
        byte* byteArray;
};

class BitWriter {
    public:
        BitWriter();
        ~BitWriter() = default;

        bool writeToFile(const std::string& filepath) const;
        std::vector<byte> getBytes() const;

        void writeBit(bool bit);
        void writeBits(unsigned long long bits, std::size_t numBits);
        void writeByte(byte byte);

        void reset();

    private:
        unsigned int bitsWritten;
        std::vector<byte> byteVector;
        byte currentByte;
};