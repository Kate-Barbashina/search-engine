#pragma once
#include <string>
#include <vector>
#include <memory>
#include <filesystem>

namespace se {

struct Document {
    std::filesystem::path path_;
    std::string title_;
    std::string content_;
    std::string get_filename() const;   
};

class DocumentReader {
public:
    virtual ~DocumentReader() = default;
    virtual std::vector<Document> read(const std::filesystem::path& path) const = 0;
};

}