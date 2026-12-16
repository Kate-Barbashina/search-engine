#pragma once
#include <vector>
#include <filesystem>
#include <fstream>
#include "se/document.hpp"
namespace se{
    class JsonReader: public DocumentReader {
    public: 
        std::vector<Document> read(const std::filesystem::path& path) const override;
    };
}