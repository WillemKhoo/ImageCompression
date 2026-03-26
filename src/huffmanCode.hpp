#pragma once
#include <array>
#include <bitset>
#include <iomanip>
#include <iostream>
#include <memory>
#include <queue>
#include <unordered_map>
#include <vector>

#include "util.hpp"

using std::byte;

constexpr unsigned int MAX_U_INT = 4294967295;

template <typename T>
struct FreqPair {
        T item;
        unsigned int freq;
};

struct BitPair {
        unsigned int bitRepresentation;
        unsigned short bitSize;
};

template <typename T>
class HuffmanNode;

template <typename T>
class Compare;

template <typename T>
class HuffmanNode {
    public:
        HuffmanNode() = default;
        ~HuffmanNode() = default;

        HuffmanNode(T data, unsigned int freq) {
            this->data = data;
            this->freq = freq;
            this->zeroPath = nullptr;
            this->onePath = nullptr;
        }

        HuffmanNode(std::shared_ptr<HuffmanNode<T>> zeroPath, std::shared_ptr<HuffmanNode<T>> onePath) {
            this->data = (T)0;
            this->freq = zeroPath->getFreq() + onePath->getFreq();
            this->zeroPath = zeroPath;
            this->onePath = onePath;
        }

        std::shared_ptr<HuffmanNode<T>> getZeroPath() const {
            return this->zeroPath;
        }

        std::shared_ptr<HuffmanNode<T>> getOnePath() const {
            return this->onePath;
        }

        bool isData() const {
            return (this->zeroPath == nullptr && this->onePath == nullptr);
        }

        unsigned int getFreq() const {
            return this->freq;
        }

        T getData() const {
            return this->data;
        }

    private:
        T data;
        unsigned int freq;
        std::shared_ptr<HuffmanNode<T>> zeroPath;
        std::shared_ptr<HuffmanNode<T>> onePath;
};

template <typename T>
class HuffmanTree {
    public:
        HuffmanTree() = default;
        ~HuffmanTree() = default;

        HuffmanTree(std::vector<T> inputVector) {
            // First, we make a frequency table
            std::unordered_map<T, unsigned int> freqTable = getFreqTable(inputVector);

            // Min heap for the nodes
            std::priority_queue<std::shared_ptr<HuffmanNode<T>>, std::vector<std::shared_ptr<HuffmanNode<T>>>, Compare<T>> minHeap;

            for (auto i : freqTable) {
                minHeap.push(std::make_shared<HuffmanNode<T>>(i.first, i.second));
            }

            // For every 2 nodes, make a connection and put it back into the heap
            while (minHeap.size() >= 2) {
                std::shared_ptr<HuffmanNode<T>> node1 = minHeap.top();
                minHeap.pop();
                std::shared_ptr<HuffmanNode<T>> node2 = minHeap.top();
                minHeap.pop();

                std::shared_ptr<HuffmanNode<T>> newRoot = std::make_shared<HuffmanNode<T>>(node1, node2);
                minHeap.push(newRoot);
            }

            // The last node will just be the single root node
            this->root = minHeap.top();
        }

        static std::unordered_map<T, unsigned int> getFreqTable(const std::vector<T> &inputVector) {
            std::unordered_map<T, unsigned int> freqTable;

            for (int i = 0; i < inputVector.size(); i++) {
                T current = inputVector[i];

                freqTable[current]++;
            }

            return freqTable;
        }

        std::unordered_map<T, BitPair> getSymbolMapping() const {
            std::unordered_map<T, BitPair> map;

            if (this->root == nullptr) {
                std::cout << "Root is not initialized" << std::endl;
                return map;
            }

            if (this->root->isData()) {
                std::cout << "Root is data / is not a real tree" << std::endl;
                return map;
            }

            // For the breadth first search
            struct bSearchNode {
                    std::shared_ptr<HuffmanNode<T>> node;
                    unsigned int bin;
                    unsigned short layer;
            };

            std::queue<bSearchNode> toCheck;

            toCheck.push({this->root, 0, 0});

            while (!toCheck.empty()) {
                bSearchNode current = toCheck.front();
                toCheck.pop();

                if (current.node == nullptr) {
                    continue;
                }

                if (current.node->isData()) {
                    map.insert(
                        {current.node->getData(),
                         {(unsigned int)current.bin, (unsigned short)(current.layer)}});

                    std::bitset<32> thing(current.bin);

                    std::cout << sizeof(unsigned int) << ",";
                    std::cout << std::setw(5) << current.node->getData() << ",";
                    std::cout << std::setw(5) << current.layer << ",";
                    std::cout << thing << "\n";

                    continue;
                }

                std::shared_ptr<HuffmanNode<T>> zeroPath = current.node->getZeroPath();
                std::shared_ptr<HuffmanNode<T>> onePath = current.node->getOnePath();
                
                toCheck.push({zeroPath, (unsigned int)(current.bin << 1), (unsigned short)(current.layer + 1)});
                toCheck.push({onePath, (unsigned int)(current.bin << 1) + 1, (unsigned short)(current.layer + 1)});
            }

            return map;
        }

    private:
        std::shared_ptr<HuffmanNode<T>> root;
};

template <typename T>
class Compare {
    public:
        bool operator()(std::shared_ptr<HuffmanNode<T>> a, std::shared_ptr<HuffmanNode<T>> b) {
            return a->getFreq() > b->getFreq();
        }
};