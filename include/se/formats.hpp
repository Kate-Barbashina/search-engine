#pragma once
#include <memory>
#include <filesystem>
#include "se/document.hpp"
namespace se {
    std::unique_ptr<DocumentReader> create_reader(const std::filesystem::path& path);
}