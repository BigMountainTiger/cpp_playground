#include "../shared/the_file_system.hpp"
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
        Record initialRecords[3] = {{101, "Alice", 100}, {102, "Bob", 100}, {103, "Charlie", 100}};
        std::fstream file(file_path_, std::ios::binary | std::ios::out | std::ios::trunc);

        file.write(reinterpret_cast<char*>(initialRecords), sizeof(initialRecords));
    }

    void update_data(int i) {
        std::streamoff byteOffset = i * sizeof(Record);
        std::fstream file(file_path_, std::ios::binary | std::ios::in | std::ios::out);

        Record r;
        file.seekg(byteOffset, std::ios::beg);
        file.read(reinterpret_cast<char*>(&r), sizeof(r));
        r.balance += 100;

        file.seekp(byteOffset, std::ios::beg);
        file.write(reinterpret_cast<char*>(&r), sizeof(r));
    }

    void update_all_data() {
        for (int i = 0; i < 3; ++i)
            update_data(i);
    }

    void read_data(int i) {
        std::fstream file(file_path_, std::ios::binary | std::ios::in);

        Record r;
        file.seekg(i * sizeof(Record), std::ios::beg);
        file.read(reinterpret_cast<char*>(&r), sizeof(r));
        std::cout << r.id << " " << r.name << " " << r.balance << "\n";
    }

    void read_all_data() {
        for (int i = 0; i < 3; ++i)
            read_data(i);
    }
};

int main() {
    auto the_file_system = TheFileSystem();
    the_file_system.create_the_directory();

    BinarySeekExample example;
    example.initiate_data();
    example.update_all_data();
    example.read_all_data();

    return 0;
}