#include "../thrift/parquet/parquet_types.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <thrift/protocol/TCompactProtocol.h>
#include <thrift/transport/TBufferTransports.h>

using apache::thrift::protocol::TCompactProtocol;
using apache::thrift::transport::TMemoryBuffer;

std::string parquet_file = "parquet_files/write_example/empty.parquet";
std::string_view magic = "PAR1";

namespace {
void create_dir() {
    std::filesystem::path dir(parquet_file);
    std::filesystem::create_directories(dir.parent_path());
}
} // namespace

void read_file_meta_data() {
    create_dir();

    std::fstream file(parquet_file, std::ios::binary | std::ios::out | std::ios::trunc);
    if (!file) {
        std::cerr << "Failed to open file\n";
        std::exit(EXIT_FAILURE);
    }

    file.write(magic.data(), magic.size());

    auto metadata = parquet::format::FileMetaData();
    metadata.version = 1;
    metadata.num_rows = 0;

    auto& schema = metadata.schema;

    // Need the schema element
    auto element = parquet::format::SchemaElement();
    element.__set_name("schema");
    element.__set_num_children(3);
    schema.push_back(element);

    // The actual column elements
    element = parquet::format::SchemaElement();
    element.__set_name("id");
    element.__set_type(parquet::format::Type::INT32);
    schema.push_back(element);

    element = parquet::format::SchemaElement();
    element.__set_name("name");
    element.__set_type(parquet::format::Type::BYTE_ARRAY);
    schema.push_back(element);

    element = parquet::format::SchemaElement();
    element.__set_name("score");
    element.__set_type(parquet::format::Type::INT32);
    schema.push_back(element);

    auto transport = std::make_shared<TMemoryBuffer>();
    auto protocol = std::make_shared<TCompactProtocol>(transport);
    metadata.write(protocol.get());

    auto footer = transport->getBufferAsString();
    file.write(reinterpret_cast<const char*>(footer.data()), footer.size());

    uint8_t len_bytes[4];
    uint32_t footer_len = static_cast<uint32_t>(footer.size());
    len_bytes[0] = static_cast<uint8_t>(footer_len & 0xFF);
    len_bytes[1] = static_cast<uint8_t>((footer_len >> 8) & 0xFF);
    len_bytes[2] = static_cast<uint8_t>((footer_len >> 16) & 0xFF);
    len_bytes[3] = static_cast<uint8_t>((footer_len >> 24) & 0xFF);

    file.write(reinterpret_cast<const char*>(len_bytes), 4);
    file.write(magic.data(), magic.size());
}

int main() { read_file_meta_data(); }