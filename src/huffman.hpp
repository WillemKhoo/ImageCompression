#pragma once

#include <array>
#include <iostream>
#include <unordered_map>

using std::byte;

constexpr unsigned short MAX_HUFF_SYMBOLS = 256;
constexpr unsigned short MAX_BITS = 16;

template <typename T>
struct BitLengthPair {
        T data = T(0);
        unsigned int bitSize = 0;
};

template <typename T>
struct BitRepresentationPair {
        T data = T(0);
        unsigned int bitRepresentation = 0;
};

template <typename T>
std::unordered_map<T, unsigned int> getFreqTable(const std::vector<T>& inputVector) {
    std::unordered_map<T, unsigned int> freqTable;

    for (int i = 0; i < inputVector.size(); i++) {
        T current = inputVector[i];

        freqTable[current]++;
    }

    return freqTable;
}

template <typename T>
std::vector<BitLengthPair<T>> getBitLengths(std::unordered_map<T, unsigned int>& freqMap, unsigned short maxBits) {
    if (std::powf(2, maxBits) < freqMap.size()) {
        std::cout << "Not enough bits to store data" << std::endl;
        return std::vector<BitLengthPair<T>>();
    }

    struct limitedNode {
            T data = T(0);
            unsigned int freq = 0;
            unsigned int size = 0;
            bool isData = false;
    };

    std::vector<limitedNode> huffNodes;

    struct {
            bool operator()(const limitedNode& node1, const limitedNode& node2) const {
                if (node1.freq == node2.freq) {
                    return node1.data < node2.data;
                }

                return node1.freq < node2.freq;
            }
    } LessThan;

    for (std::pair<T, unsigned int> pair : freqMap) {
        limitedNode node = {pair.first, pair.second, 0, true};

        huffNodes.push_back(node);
    }

    std::sort(huffNodes.begin(), huffNodes.end(), LessThan);

    std::vector<std::vector<limitedNode>> intermediateNodes;
    intermediateNodes.push_back(huffNodes);
    std::vector<limitedNode> toAdd;

    auto print = [](std::vector<limitedNode> huffNodes) {
        std::cout << "Data: ";

        for (int i = 0; i < huffNodes.size(); i++) {
            std::cout << std::setw(3);
            std::cout << huffNodes[i].data << " ";
        }

        std::cout << "\n";
        std::cout << "Freq: ";

        for (int i = 0; i < huffNodes.size(); i++) {
            std::cout << std::setw(3);
            std::cout << huffNodes[i].freq << " ";
        }

        std::cout << "\n";
        std::cout << "Size: ";

        for (int i = 0; i < huffNodes.size(); i++) {
            std::cout << std::setw(3);
            std::cout << huffNodes[i].size << " ";
        }

        std::cout << "\n";
        std::cout << "IsIt: ";

        for (int i = 0; i < huffNodes.size(); i++) {
            std::cout << std::setw(3);
            std::cout << huffNodes[i].isData << " ";
        }

        std::cout << "\n";
        std::cout << std::endl;
    };

    for (int j = 0; j < maxBits - 1; j++) {
        const size_t size = huffNodes.size();

        for (int i = 0; i < size - 1; i += 2) {
            limitedNode newNode;

            newNode.data = 0;
            newNode.isData = false;
            newNode.freq = huffNodes[i].freq + huffNodes[i + 1].freq;

            toAdd.push_back(newNode);
        }

        huffNodes = intermediateNodes[0];

        for (limitedNode node : toAdd) {
            huffNodes.push_back(node);
        }

        toAdd.clear();

        std::sort(huffNodes.begin(), huffNodes.end(), LessThan);

        intermediateNodes.push_back(huffNodes);
    }

    unsigned int numToCheck = 2 * freqMap.size() - 2;
    unsigned int numMerged = 0;
    unsigned int numSymbol = 0;

    for (int j = intermediateNodes.size() - 1; j >= 0; j--) {
        std::vector<limitedNode>& step = intermediateNodes[j];
        std::vector<limitedNode>& original = intermediateNodes[0];

        for (unsigned int i = 0; i < numToCheck; i++) {
            limitedNode* node = &step[i];

            if (node->isData) {
                original[numSymbol].size++;
                numSymbol++;
            } else {
                numMerged++;
            }
        }

        numToCheck = numMerged * 2;
        numMerged = 0;
        numSymbol = 0;
    }

    std::vector<BitLengthPair<T>> pairList;

    for (limitedNode node : intermediateNodes[0]) {
        pairList.push_back({node.data, node.size});
    }

    std::reverse(pairList.begin(), pairList.end());

    return pairList;
}

template <typename T>
std::vector<BitRepresentationPair<T>> getBitRepresentations(std::vector<BitLengthPair<T>> bitLengthPairs) {
    std::vector<BitRepresentationPair<T>> bitRepresentPairs;

    unsigned int code = 0;

    for (std::size_t i = 0; i < bitLengthPairs.size(); i++) {
        BitLengthPair<T> currentPair = bitLengthPairs[i];
        BitLengthPair<T> nextPair;

        if (i == bitLengthPairs.size() - 1) {
            nextPair = bitLengthPairs[i];
        } else {
            nextPair = bitLengthPairs[i + 1];
        }

        BitRepresentationPair<T> pair = {currentPair.data, code};

        code = (code + 1) << (nextPair.bitSize - currentPair.bitSize);

        bitRepresentPairs.push_back(pair);
    }

    return bitRepresentPairs;
}