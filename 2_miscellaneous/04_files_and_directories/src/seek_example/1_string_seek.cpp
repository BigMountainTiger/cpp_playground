#include "../shared/the_file_system.hpp"
#include <fstream>
#include <iostream>
#include <string>

class StringSeekExample {
  private:
    std::string file_path_ = "example_folder/example.txt";

  public:
    void run_seekp() {
        std::fstream file(file_path_, std::ios::out | std::ios::trunc);
        if (!file) {
            std::cerr << "Error opening file!\n";
            return;
        }

        file << "Hello, World!";
        file.seekp(7, std::ios::beg);
        file << "C++";
    }

    void run_seekg() {
        std::ifstream file(file_path_, std::ios::in);
        if (!file) {
            std::cerr << "Error opening file!\n";
            return;
        }

        std::string content;

        std::getline(file, content);
        std::cout << "Content -> " << content << "\n";

        file.seekg(-6, std::ios::end);
        std::getline(file, content);
        std::cout << "Last part -> " << content << "\n";
    }

    void read_entire_file() {
        std::ifstream file(file_path_, std::ios::in);
        if (!file) {
            std::cerr << "Error opening file!\n";
            return;
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();
        std::cout << "Entire file -> " << buffer.str() << "\n";
    }
};

int main() {
    auto the_file_system = TheFileSystem();
    the_file_system.create_the_directory();

    StringSeekExample example;
    example.run_seekp();
    example.run_seekg();
    example.read_entire_file();

    return 0;
}