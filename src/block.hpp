#pragma once

#include <iostream>

#include "arrayImage.hpp"

template <typename T>
class ImageBlock {
    public:
        ImageBlock() = default;

        ImageBlock(unsigned int startX, unsigned int startY, unsigned int blockSize) {
            this->totalPixels = blockSize * blockSize;
            this->blockSize = blockSize;
            this->startX = startX;
            this->startY = startY;

            pixels = new T[this->totalPixels];

            for (int i = 0; i < this->totalPixels; i++) {
                pixels[i] = (T)NULL;
            }
        }

        ImageBlock(const ImageBlock& toCopy) {
            this->blockSize = toCopy.blockSize;
            this->startX = toCopy.startX;
            this->startY = toCopy.startY;
            this->totalPixels = toCopy.totalPixels;

            this->pixels = new T[this->totalPixels];

            for (int i = 0; i < this->totalPixels; i++) {
                this->pixels[i] = toCopy.pixels[i];
            }
        }

        ImageBlock(Image<T>& image, unsigned int startX, unsigned int startY, unsigned int blockSize) {
            this->totalPixels = blockSize * blockSize;
            this->blockSize = blockSize;
            this->startX = startX;
            this->startY = startY;

            pixels = new T[this->totalPixels];

            for (int y = 0; y < blockSize; y++) {
                for (int x = 0; x < blockSize; x++) {
                    int xGet = min<int>(startX + x, image.getWidth() - 1);
                    int yGet = min<int>(startY + y, image.getHeight() - 1);

                    T pixel = image.getPixel(xGet, yGet);

                    setPixel(x, y, pixel);
                }
            }
        }

        ~ImageBlock() {
            if (pixels != nullptr) {
                delete[] pixels;
            }

            pixels = nullptr;
        }

        ImageBlock& operator=(const ImageBlock& toCopy) {
            copy(this, toCopy);

            return *this;
        }

        Image<T> convertToImage() {
            Image<T> converted(this->blockSize, this->blockSize);

            for (int y = 0; y < this->blockSize; y++) {
                for (int x = 0; x < this->blockSize; x++) {
                    T pixel = this->getPixel(x, y);

                    converted.setPixel(x, y, pixel);
                }
            }

            return converted;
        }

        std::vector<T> getRow(unsigned int row) {
            std::vector<T> toReturn;

            if (row >= blockSize) {
                std::cout << "Invalid row number" << std::endl;

                return toReturn;
            }

            for (int i = 0; i < blockSize; i++) {
                toReturn.push_back(pixels[i + row * blockSize]);
            }

            return toReturn;
        }

        std::vector<T> getCol(unsigned int col) {
            std::vector<T> toReturn;

            if (col >= blockSize) {
                std::cout << "Invalid col number" << std::endl;

                return toReturn;
            }

            for (int i = 0; i < blockSize; i++) {
                toReturn.push_back(pixels[col + i * blockSize]);
            }

            return toReturn;
        }

        static ImageBlock<T> createBlockFromZigZag(std::vector<T> zigZagVector, unsigned int startX, unsigned int startY, unsigned int blockSize) {
            ImageBlock<T> newImage(startX, startY, blockSize);
            
            int x = 0;
            int y = 0;

            bool isLeft = false;

            for (int i = 0; i < zigZagVector.size(); i++) {
                newImage.setPixel(x, y, zigZagVector[i]);

                if (x == blockSize - 1 && y == blockSize - 1) {
                    break;
                }

                if (isLeft) {
                    if (y == blockSize - 1) {
                        isLeft = false;
                        x++;
                    } else if (x == 0) {
                        isLeft = false;
                        y++;
                    } else {
                        x--;
                        y++;
                    }
                } else {
                    if (x == blockSize - 1) {
                        isLeft = true;
                        y++;
                    } else if (y == 0) {
                        isLeft = true;
                        x++;
                    } else {
                        x++;
                        y--;
                    }
                }
            }

            return newImage;
        }

        std::vector<T> getZigZagVector() {
            std::vector<T> toReturn;

            int x = 0;
            int y = 0;

            bool isLeft = false;

            while (x < blockSize && y < blockSize) {
                toReturn.push_back(getPixel(x, y));

                if (x == blockSize - 1 && y == blockSize - 1) {
                    break;
                }

                if (isLeft) {
                    if (y == blockSize - 1) {
                        isLeft = false;
                        x++;
                    } else if (x == 0) {
                        isLeft = false;
                        y++;
                    } else {
                        x--;
                        y++;
                    }
                } else {
                    if (x == blockSize - 1) {
                        isLeft = true;
                        y++;
                    } else if (y == 0) {
                        isLeft = true;
                        x++;
                    } else {
                        x++;
                        y--;
                    }
                }
            }

            return toReturn;
        }

        void setRow(unsigned int row, std::vector<T> values) {
            if (row >= blockSize) {
                std::cout << "Invalid row size" << std::endl;
                return;
            }

            for (int x = 0; x < blockSize; x++) {
                this->setPixel(x, row, values[x]);
            }
        }

        void setCol(unsigned int col, std::vector<T> values) {
            if (col >= blockSize) {
                std::cout << "Invalid col number" << std::endl;
            }

            for (int y = 0; y < blockSize; y++) {
                this->setPixel(col, y, values[y]);
            }
        }

        void setPixel(int x, int y, T toSet) {
            if (x >= blockSize) {
                std::cout << "Index out of bounds" << std::endl;
                return;
            }

            if (y >= blockSize) {
                std::cout << "Index out of bounds" << std::endl;
                return;
            }

            int index = (y * blockSize) + (x % blockSize);

            pixels[index] = toSet;
        }

        void setPixel(int index, T toSet) {
            if (index >= totalPixels) {
                std::cout << "Index out of bounds" << std::endl;
                return;
            }

            pixels[index] = toSet;
        }

        T getPixel(int x, int y) {
            if (x >= blockSize) {
                std::cout << "Index out of bounds" << std::endl;
                return pixels[0];
            }

            if (y >= blockSize) {
                std::cout << "Index out of bounds" << std::endl;
                return pixels[0];
            }

            int index = (y * blockSize) + (x % blockSize);

            return pixels[index];
        }

        T getPixel(int index) {
            if (index >= totalPixels) {
                std::cout << "Index out of bounds" << std::endl;
                return pixels[0];
            }

            return pixels[index];
        }

        void setPixels(T* pixels) {
            for (int i = 0; i < this->blockSize; i++) {
                this->pixels[i] = pixels[i];
            }
        }

        T* getPixels() {
            return this->pixels;
        }

        unsigned int getBlockSize() {
            return blockSize;
        }

        unsigned int getStartX() {
            return startX;
        }

        unsigned int getStartY() {
            return startY;
        }

        bool isStartBlock() {
            return (startX == 0 && startY == 0);
        }

    private:
        T* pixels;
        unsigned int blockSize;
        unsigned int totalPixels;
        unsigned int startX;
        unsigned int startY;

        void copy(ImageBlock* source, const ImageBlock& toCopy) {
            source->blockSize = toCopy.blockSize;
            source->startX = toCopy.startX;
            source->startY = toCopy.startY;
            source->totalPixels = toCopy.totalPixels;

            source->pixels = new T[source->totalPixels];

            for (int i = 0; i < source->totalPixels; i++) {
                source->pixels[i] = toCopy.pixels[i];
            }
        }
};