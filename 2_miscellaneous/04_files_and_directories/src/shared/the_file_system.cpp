#include "the_file_system.hpp"
#include <cstdio>

namespace fs = std::filesystem;

TheFileSystem::TheFileSystem() { path_ = "example_folder"; }

TheFileSystem::~TheFileSystem() {
    printf("Removing the directory: %s\n", path_.c_str());
    if (fs::exists(path_)) {
        fs::remove_all(path_);
    }
}

void TheFileSystem::create_the_directory() {
    printf("Creating the directory: %s\n", path_.c_str());
    if (!fs::exists(path_)) {
        fs::create_directory(path_);
    }
}