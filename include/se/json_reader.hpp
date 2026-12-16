#pragma once
#include <string>
#include <vector>
#include <memory>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include "se/document.hpp"
namespace se{
    class JsonReader: public DocumentReader {
    public: 
        std::vector<Document> read(const std::filesystem::path& path) const override;
    };
}