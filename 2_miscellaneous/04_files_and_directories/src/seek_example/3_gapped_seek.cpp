#include "../shared/the_file_system.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

struct Record {
    int id;
    char name[20];
    double balance;
};

class BinarySeekExample {
  private:
    std::string file_path_ = "example_folder/example.dat";

  public:
    void initiate_data() {
        Record r1 = {1, "Alice", 100};
        Record r2 = {2, "Bob", 200};

        std::fstream file(file_path_, std::ios::binary | std::ios::out | std::ios::trunc);
        file.write(reinterpret_cast<char*>(&r1), sizeof(r1));

        file.seekp(1000, std::ios::cur);
        file.write(reinterpret_cast<char*>(&r2), sizeof(r2));
    }

    void print_file_size() {
        std::cout << "Record size: " << sizeof(Record) << "\n";
        std::cout << "File size: " << std::filesystem::file_size(file_path_) << "\n";
    }

    void read_data() {
        std::fstream file(file_path_, std::ios::binary | std::ios::in);
        Record r;
        file.read(reinterpret_cast<char*>(&r), sizeof(r));
        std::cout << r.id << " " << r.name << " " << r.balance << "\n";

        file.seekg(1000, std::ios::cur);
        file.read(reinterpret_cast<char*>(&r), sizeof(r));
        std::cout << r.id << " " << r.name << " " << r.balance << "\n";
    }
};

int main() {
    auto the_file_system = TheFileSystem();
    the_file_system.create_the_directory();

    BinarySeekExample example;
    example.initiate_data();
    example.print_file_size();
    example.read_data();

    return 0;
}