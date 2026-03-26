cmake_minimum_required(VERSION 4.0.0)
project(image)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(image src/main.cpp)
target_sources(image
    PRIVATE
    src/compressionManager.cpp
    src/compressionManager.hpp
    src/arrayImage.hpp
    src/bitIO.cpp
    src/bitIO.hpp
    src/colorConversions.cpp
    src/colorConversions.hpp
    src/compressedImage.cpp
    src/compressedImage.hpp
    src/DCT.cpp
    src/DCT.hpp
    src/huffmanCode.hpp
    src/quantization.cpp
    src/quantization.hpp
    src/runLength.cpp
    src/runLength.hpp
    src/util.cpp
    src/util.hpp
)