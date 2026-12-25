#pragma once

#include <filesystem>

namespace fs = std::filesystem;

class TheFileSystem {
  private:
    fs::path path_;

  public:
    TheFileSystem();
    virtual ~TheFileSystem();

    virtual void create_the_directory();
};