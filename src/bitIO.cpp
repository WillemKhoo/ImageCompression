#include "bitIO.hpp"

#include <cmath>

BitReader::BitReader(std::string filepath) {
    this->bitsRead = 0;
    this->totalBits = 0;
    this->paddingBits = 0;
    this->byteArray = nullptr;

    std::ifstream fileStream;

    fileStream.open(filepath, std::ios::binary);

    if (fileStream.fail()) {
        std::cout << "Failed to open file " << filepath << std::endl;
        return;
    }

    std::vector<byte> bytesRead;

    char byteRead;

    while (fileStream.get(byteRead)) {
        bytesRead.push_back((byte)byteRead);
    }

    fileStream.close();

    this->byteArray = new byte[bytesRead.size()];

    for (int i = 0; i < bytesRead.size(); i++) {
        this->byteArray[i] = bytesRead[i];
    }

    this->totalBits = bytesRead.size() * 8;
}

BitReader::BitReader(std::vector<byte> bytes, int totalBits) {
    this->byteArray = new byte[bytes.size()];

    for (int i = 0; i < bytes.size(); i++) {
        this->byteArray[i] = bytes[i];
    }

    this->totalBits = totalBits;

    if (totalBits % 8 == 0) {
        this->paddingBits = 0;
    } else {
        this->paddingBits = 8 - totalBits % 8;
    }

    this->bitsRead = 0;
}

BitReader::BitReader(byte* byteArray, int totalBits) {
    int size = totalBits / 8;
    if (totalBits % 8 > 0) {
        size++;
    }

    this->byteArray = new byte[size];

    for (int i = 0; i < size; i++) {
        this->byteArray[i] = byteArray[i];
    }

    this->totalBits = totalBits;

    if (totalBits % 8 == 0) {
        this->paddingBits = 0;
    } else {
        this->paddingBits = 8 - totalBits % 8;
    }

    this->bitsRead = 0;
}

BitReader::~BitReader() {
    delete[] byteArray;
}

bool BitReader::isNext() {
    return bitsRead < totalBits;
}

bool BitReader::nextBit() {
    if (!this->isNext()) {
        std::cout << "ERROR: (BitWriter : nextBit) No more bts to read" << std::endl;

        return false;
    }

    unsigned int bitToRead = bitsRead;

    unsigned int byteIndex = bitToRead / 8;
    unsigned int bitOffset = 7 - bitToRead % 8;

    byte toRead = byteArray[byteIndex];
    byte bitMask = (byte)0b1;

    byte bitToReturn = toRead >> bitOffset;

    this->bitsRead++;

    return (bool)(bitToReturn & bitMask);
}

unsigned int BitReader::remainingBits() {
    return totalBits - bitsRead;
}

#define MAX_BITS_READ 32
// Max 32 bits to be read
unsigned int BitReader::nextBits(unsigned int numBits) {
    if (numBits > MAX_BITS_READ) {
        std::cout << "ERROR: (BitWriter : nextBits) Reading more than " << MAX_BITS_READ << " bits" << std::endl;
        return 0;
    }

    unsigned int numToRead = numBits;

    if (numBits > remainingBits()) {
        std::cout << "ERROR: (BitWriter : nextBits) Reading more bits than there is left, reading until last bit" << std::endl;

        numToRead = remainingBits();
    }

    unsigned int toReturn = 0;

    for (int i = numToRead - 1; i >= 0; i--) {
        toReturn += ((unsigned int)nextBit() * (unsigned int)std::powf(2, i));
    }

    return toReturn;
}

void BitReader::reset() {
    this->bitsRead = 0;
}

BitWriter::BitWriter() {
    this->currentByte = (byte)0;
    this->bitsWritten = 0;
}

BitWriter::~BitWriter() {
}

void BitWriter::writeToFile(std::string filepath) {
    std::vector<byte> bytes = this->getBytes();

    std::ofstream outputStream(filepath);

    for (byte byteToWrite : bytes) {
        outputStream << (char)byteToWrite;
    }

    outputStream.close();
}

std::vector<byte> BitWriter::getBytes() {
    std::vector<byte> toReturn = this->byteVector;

    if (this->bitsWritten % 8 != 0) {
        byte returnByte = (byte)(this->currentByte << (8 - (this->bitsWritten % 8)));

        toReturn.push_back(returnByte);
    }

    return toReturn;
}

void BitWriter::writeBit(bool bit) {
    this->currentByte = (this->currentByte << 1);
    this->currentByte = (byte)((unsigned short)this->currentByte + bit);

    this->bitsWritten++;

    if (this->bitsWritten % 8 == 0) {
        this->byteVector.push_back(this->currentByte);
        this->currentByte = (byte)0;
        this->bitsWritten = 0;
    }
}

void BitWriter::writeByte(byte byte) {
    for (int i = 7; i >= 0; i--) {
        int toWrite = (int)(byte) >> i;
        toWrite = toWrite & 0b1;
        
        this->writeBit(toWrite);
    }
}

void BitWriter::reset() {
    this->byteVector.clear();
    this->currentByte = (byte)0;
}