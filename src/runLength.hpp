#pragma once

#include <vector>

#include "block.hpp"
#include "huffman.hpp"

using std::byte;

constexpr std::size_t TOTAL_BLOCK_SIZE = 8 * 8;

struct JpegRunLengthNode {
        unsigned short bits = 0;
        unsigned short precedingZeros = 0;
        unsigned short bitSize = 0;
};

constexpr JpegRunLengthNode EOBNode = {0, 0, 0};

template <typename T>
std::vector<JpegRunLengthNode> jpegRunLengthEncode(const std::vector<T>& blockData, const std::unordered_map<T, BitRepresentationPair>& huffTable) {
    std::vector<JpegRunLengthNode> runLengthNodes;

    if (blockData.size() != TOTAL_BLOCK_SIZE) {
        std::cout << "Vector size not equal to " << TOTAL_BLOCK_SIZE << std::endl;
        return runLengthNodes;
    }

    std::size_t i = 0;
    std::size_t numZero = 0;

    // Get all the nodes, maximum number of zeros is 16
    for (std::size_t i = 0; i < blockData.size(); i++) {
        T data = blockData[i];

        if (data == (T)0 && numZero < 16) {
            numZero++;
        } else if (data == (T)0) {
            JpegRunLengthNode node;
            node.bits = 0;
            node.bitSize = 0;
            node.precedingZeros = numZero;
            numZero = 0;

            runLengthNodes.push_back(node);
        } else {
            JpegRunLengthNode node;
            node.bits = huffTable.at(data).bitRepresentation;
            node.bitSize = huffTable.at(data).bitSize;
            node.precedingZeros = numZero;

            numZero = 0;
            runLengthNodes.push_back(node);
        }
    }

    // Reduce the back end so that only final node comes last, not empty 0 nodes
    while (runLengthNodes.size() > 0 &&
           runLengthNodes[runLengthNodes.size() - 1].bitSize == 0 &&
           runLengthNodes[runLengthNodes.size() - 1].bits == 0) {
        runLengthNodes.pop_back();
    }

    runLengthNodes.push_back(EOBNode);

    return runLengthNodes;
}

template <typename T>
std::vector<T> jpegRunLengthDecode(const std::vector<JpegRunLengthNode>& nodes, const std::unordered_map<T, BitRepresentationPair>& huffTable) {
    std::vector<T> decodedVector;

    std::size_t count = 0;

    for (JpegRunLengthNode node : nodes) {
        if (node.precedingZeros == 0 && node.bitSize == 0) {
            for (std::size_t j = 0; j < TOTAL_BLOCK_SIZE - count; j++) {
                decodedVector.push_back((T)0);
            }

            break;
        }

        for (std::size_t i = 0; i < node.precedingZeros; i++) {
            decodedVector.push_back((T)0);
            count++;
        }

        for (auto pair : huffTable) {
            if (pair.second.bitRepresentation == node.bits && pair.second.bitSize == node.bitSize) {
                decodedVector.push_back(pair.first);
                count++;
                break;
            }
        }
    }

    return decodedVector;
}

template <typename T>
std::vector<JpegRunLengthNode> jpegRunLengthEncodeVector(std::vector<ImageBlock<T>>& inputBlocks, const std::unordered_map<T, BitRepresentationPair>& huffTable) {
    std::vector<JpegRunLengthNode> nodes;

    for (ImageBlock<T>& block : inputBlocks) {
        std::vector<JpegRunLengthNode> blockNodes = jpegRunLengthEncode<T>(block.getZigZagVector(), huffTable);

        nodes.insert(nodes.end(),
                     std::make_move_iterator(blockNodes.begin()),
                     std::make_move_iterator(blockNodes.end()));
    }

    return nodes;
}

template <typename T>
std::vector<ImageBlock<T>> jpegRunLengthDecodeVector(std::vector<JpegRunLengthNode>& nodes,
                                                     const std::unordered_map<T, BitRepresentationPair>& huffTable,
                                                     std::size_t numBlockX,
                                                     std::size_t numBlockY,
                                                     std::size_t blockSize) {
    std::vector<ImageBlock<T>> blocks;

    std::size_t numBlocks = 0;

    std::vector<T> decodedVector;
    std::size_t count = 0;

    for (JpegRunLengthNode node : nodes) {
        if (node.precedingZeros == 0 && node.bitSize == 0) {
            for (std::size_t j = 0; j < TOTAL_BLOCK_SIZE - count; j++) {
                decodedVector.push_back((T)0);
            }

            std::size_t startX = (numBlocks % numBlockX) * blockSize;
            std::size_t startY = (numBlocks / numBlockX) * blockSize;

            blocks.push_back(ImageBlock<T>::createBlockFromZigZag(decodedVector, startX, startY, blockSize));

            numBlocks++;

            decodedVector.clear();
            count = 0;

            continue;
        }

        for (std::size_t i = 0; i < node.precedingZeros; i++) {
            decodedVector.push_back((T)0);
            count++;
        }

        for (auto pair : huffTable) {
            if (pair.second.bitRepresentation == node.bits && pair.second.bitSize == node.bitSize) {
                decodedVector.push_back(pair.first);
                count++;
                break;
            }
        }
    }

    return blocks;
}