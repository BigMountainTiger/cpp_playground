#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

class TheFileSystem {
  private:
    fs::path path_ = "example_folder";

  public:
    virtual ~TheFileSystem() {
        printf("Removing the directory: %s\n", path_.c_str());
        if (fs::exists(path_)) {
            fs::remove_all(path_);
        }
    }

    void create_the_directory() {
        printf("Creating the directory: %s\n", path_.c_str());
        if (!fs::exists(path_)) {
            fs::create_directory(path_);
        }
    }
};

class TheTextFile {
  private:
    std::string file_name_ = "example_folder/basic_example_file.txt";

  public:
    virtual ~TheTextFile() = default;

    void write() {
        std::ofstream outFile(file_name_);
        if (!outFile.is_open()) {
            printf("Error opening file for writing!\n");
            return;
        }

        outFile << "Hello, C++!\n";
        outFile << "Writing a second line.\n";
        outFile.close();
    }

    void Read() {
        std::ifstream inFile(file_name_);
        if (!inFile.is_open()) {
            printf("Error opening file for reading!\n");
            return;
        }

        std::string line;
        while (std::getline(inFile, line)) {
            printf("%s\n", line.c_str());
        }

        inFile.close();
    }
};

struct Player {
    int id;
    double score;
};

class TheBinaryFile {
  private:
    std::string file_name_ = "example_folder/basic_example_file.dat";

  public:
    virtual ~TheBinaryFile() = default;

    void write() {
        Player player = {1, 95.5};

        std::ofstream outFile(file_name_, std::ios::binary);
        if (!outFile.is_open()) {
            printf("Error opening file for writing!\n");
            return;
        }

        outFile.write(reinterpret_cast<const char*>(&player), sizeof(Player));
        outFile.close();
    }

    void read() {
        Player player;

        std::ifstream inFile(file_name_, std::ios::binary);
        if (!inFile.is_open()) {
            printf("Error opening file for reading!\n");
            return;
        }

        inFile.read(reinterpret_cast<char*>(&player), sizeof(Player));
        inFile.close();

        printf("Player ID: %d, Score: %.1f\n", player.id, player.score);
    }
};

int main() {
    auto the_file_system = TheFileSystem();
    the_file_system.create_the_directory();

    auto the_text_file = TheTextFile();
    the_text_file.write();
    the_text_file.Read();

    auto the_binary_file = TheBinaryFile();
    the_binary_file.write();
    the_binary_file.read();

    return 0;
}