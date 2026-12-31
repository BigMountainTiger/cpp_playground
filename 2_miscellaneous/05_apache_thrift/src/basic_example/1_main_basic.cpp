#include "../thrift/basic_example/basic_example_types.h"
#include <iostream>
#include <memory>
#include <string>
#include <thrift/protocol/TCompactProtocol.h>
#include <thrift/transport/TBufferTransports.h>

using apache::thrift::protocol::TCompactProtocol;
using apache::thrift::transport::TMemoryBuffer;

std::string serialize() {
    auto user = std::make_unique<BasicExample>();
    user->id = 1;
    user->name = "Alice";
    user->active = true;

    auto transport = std::make_shared<TMemoryBuffer>();
    auto protocol = std::make_shared<TCompactProtocol>(transport);
    user->write(protocol.get());

    return transport->getBufferAsString();
}

std::unique_ptr<BasicExample> deserialize(const std::string& data) {
    auto user = std::make_unique<BasicExample>();
    auto transport = std::make_shared<TMemoryBuffer>(reinterpret_cast<uint8_t*>(const_cast<char*>(data.data())), data.size());
    auto protocol = std::make_shared<TCompactProtocol>(transport);
    user->read(protocol.get());

    // No need to call std::move
    // compiler automatically call std::move()
    return user;
}

int main() {
    std::string serialized = serialize();
    auto user = deserialize(serialized);

    std::cout << "\nDeserialized user:" << "\n";
    std::cout << "id: " << user->id << "\n";
    std::cout << "name: " << user->name << "\n";
    std::cout << "active: " << user->active << "\n";
}