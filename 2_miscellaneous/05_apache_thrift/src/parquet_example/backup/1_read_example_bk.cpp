#include "../../thrift/parquet/parquet_types.h"
#include <fstream>
#include <iostream>
#include <string>
#include <thrift/protocol/TCompactProtocol.h>
#include <thrift/transport/TBufferTransports.h>

std::string parquet_file = "parquet_files/read_only/student.parquet";

parquet::format::FileMetaData ReadParquetFileMetaData(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open Parquet file: " + file_path);
    }

    std::streamsize file_size = file.tellg();
    if (file_size < 12) {
        throw std::runtime_error("File is too small to be a valid Parquet file.");
    }

    char buf[8];
    file.seekg(-8, std::ios::end);
    file.read(buf, 8);
    if (std::string(buf + 4, 4) != "PAR1") {
        std::cerr << "Invalid parquet file\n";
        std::exit(EXIT_FAILURE);
    }

    uint32_t metadata_len = ((uint32_t)buf[0]) | ((uint32_t)buf[1] << 8) | ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);

    std::cout << metadata_len << "\n";

    // header magic + metadata length + footer magic = 12 bytes
    if (static_cast<std::streamsize>(metadata_len) + 12 > file_size) {
        throw std::runtime_error("Corrupted Parquet footer: invalid metadata length.");
    }

    file.seekg(-(8 + static_cast<int>(metadata_len)), std::ios::end);

    std::vector<uint8_t> buffer(metadata_len);
    file.read(reinterpret_cast<char*>(buffer.data()), metadata_len);

    // 3. Deserialize using Thrift TCompactProtocol
    auto memory_buffer = std::make_shared<apache::thrift::transport::TMemoryBuffer>(buffer.data(), static_cast<uint32_t>(buffer.size()));
    apache::thrift::protocol::TCompactProtocol protocol(memory_buffer);

    parquet::format::FileMetaData file_metadata;
    file_metadata.read(&protocol);

    return file_metadata;
}

int main() {
    auto meta = ReadParquetFileMetaData(parquet_file);
    std::cout << meta.version << "\n";
}