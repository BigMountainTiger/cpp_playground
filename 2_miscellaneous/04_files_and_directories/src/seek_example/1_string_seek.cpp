#include "../shared/the_file_system.hpp"

int main() {
    auto the_file_system = TheFileSystem();
    the_file_system.create_the_directory();

    return 0;
}