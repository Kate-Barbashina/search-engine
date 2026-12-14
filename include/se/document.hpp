#pragma once
#include <string>
#include <filesystem>

namespace se {

struct Document {
    std::filesystem::path path_;
    std::string title_;
    std::string content_;

    std::string get_filename() const;   
};

}