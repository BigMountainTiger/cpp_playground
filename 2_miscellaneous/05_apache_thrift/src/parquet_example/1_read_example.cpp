#include "../thrift/parquet/parquet_types.h"
#include <fstream>
#include <iostream>
#include <string>
#include <thrift/protocol/TCompactProtocol.h>
#include <thrift/transport/TBufferTransports.h>

std::string parquet_file = "parquet_files/read_only/student.parquet";

std::unique_ptr<parquet::format::FileMetaData> read_file_meta_data() {
    std::fstream file(parquet_file, std::ios::binary | std::ios::in);
    if (!file) {
        std::cerr << "Failed to open file\n";
        std::exit(EXIT_FAILURE);
    }

    char buf[8];
    file.seekg(-8, std::ios::end);
    file.read(buf, 8);
    if (std::string(buf + 4, 4) != "PAR1") {
        std::cerr << "Invalid parquet file\n";
        std::exit(EXIT_FAILURE);
    }

    int32_t metadata_len = ((uint32_t)buf[0]) | ((uint32_t)buf[1] << 8) | ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);

    std::vector<uint8_t> meta_buffer(metadata_len);
    file.seekg(-(8 + metadata_len), std::ios::end);
    file.read(reinterpret_cast<char*>(meta_buffer.data()), metadata_len);

    auto file_metadata = std::make_unique<parquet::format::FileMetaData>();
    auto transport = std::make_shared<apache::thrift::transport::TMemoryBuffer>(meta_buffer.data(), static_cast<uint32_t>(meta_buffer.size()));
    auto protocol = std::make_shared<apache::thrift::protocol::TCompactProtocol>(transport);
    file_metadata->read(protocol.get());

    return file_metadata;
}

int main() {
    auto file_metadata = read_file_meta_data();
    auto row_groups = file_metadata->row_groups;

    for (auto& g : row_groups) {
        for (auto& c : g.columns) {
            std::cout << c.meta_data.__isset.dictionary_page_offset << "\n";
            std::cout << c.meta_data.dictionary_page_offset << "\n";
            std::cout << c.meta_data.type << "\n";
        }
    }
}