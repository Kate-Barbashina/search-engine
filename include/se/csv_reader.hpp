#pragma once
#include <string>
#include <vector>
#include <memory>
#include <filesystem>
#include "se/document.hpp"
namespace se{
    class CsvReader: public DocumentReader {
    public: 
        std::vector<Document> read(const std::filesystem::path& path) const override;
    };
}