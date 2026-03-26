#pragma once

#include <vector>
#include <iostream>
#include <fstream>

using std::byte;

class BitReader {
    public:
        BitReader() = default;
        BitReader(std::string filepath);
        BitReader(std::vector<byte> bytes, int totalBits);
        BitReader(byte* byteArray, int totalBits);
        ~BitReader();

        bool nextBit();
        bool isNext();
        unsigned int remainingBits();
        
        // Max 32 bits to be read
        unsigned int nextBits(unsigned int numBits);
        void reset();

    private:
        unsigned int totalBits;
        unsigned int paddingBits;
        unsigned int bitsRead;
        byte* byteArray;
};

class BitWriter {
    public:
        BitWriter();
        ~BitWriter();

        void writeToFile(std::string filepath);

        std::vector<byte> getBytes();

        void writeBit(bool bit);
        void writeByte(byte byte);

        void reset();
    private:
        unsigned int bitsWritten;
        std::vector<byte> byteVector;
        byte currentByte;
};