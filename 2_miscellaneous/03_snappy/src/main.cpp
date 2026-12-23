#include <snappy.h>
#include <cassert>
#include <iostream>
#include <vector>
#include <string>
#include <cstring>

void compress() {
    std::string input = "Hello Snappy! Repeating text compresses much better: "
                        "Hello Snappy! Hello Snappy! Hello Snappy!";
    std::string compressed;
    std::string uncompressed;

    // 1. Compress the input string
    snappy::Compress(input.data(), input.size(), &compressed);

    std::cout << "Original size:   " << input.size() << " bytes\n";
    std::cout << "Compressed size: " << compressed.size() << " bytes\n";

    // 2. Uncompress back into a string (returns false if data is corrupted)
    bool success = snappy::Uncompress(compressed.data(), compressed.size(), &uncompressed);

    if (success) {
        assert(input == uncompressed);
        std::cout << "Decompressed successfully!\n";
    } else {
        std::cerr << "Decompression failed: corrupted input.\n";
    }
}

void raw_compress() {
    const char* input = "Raw buffer compression example with Snappy.";
    size_t input_length = std::strlen(input);

    // 1. Allocate the maximum possible compressed size
    size_t max_compressed_len = snappy::MaxCompressedLength(input_length);
    std::vector<char> compressed(max_compressed_len);
    size_t compressed_length = 0;

    snappy::RawCompress(input, input_length, compressed.data(), &compressed_length);

    // 2. Determine the exact uncompressed size before allocating the output buffer
    size_t uncompressed_length = 0;
    if (!snappy::GetUncompressedLength(compressed.data(), compressed_length, &uncompressed_length)) {
        std::cerr << "Invalid compressed data.\n";
        return;
    }

    std::vector<char> uncompressed(uncompressed_length);
    if (snappy::RawUncompress(compressed.data(), compressed_length, uncompressed.data())) {
        std::cout << "Decompressed: " << std::string(uncompressed.data(), uncompressed_length) << "\n";
    }
}

int main() {
    std::cout << "Compressing...\n";
    compress();

    std::cout << "\n" << "Raw compressing...\n";
    raw_compress();

    return 0;
}