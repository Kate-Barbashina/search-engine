#pragma once
#include <string>
#include <vector>
#include <memory>
#include <filesystem>
#include "se/document.hpp"
namespace se{
    std::vector<std::string> parse_el(const std::string& el);
    class CsvReader: public DocumentReader {
    public: 
        std::vector<Document> read(const std::filesystem::path& path) const override;
    };
}