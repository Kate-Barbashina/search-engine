#include <iostream>
#include <filesystem>
#include <stdexcept>
#include "se/document.hpp"
#include "se/formats.hpp"
#include "se/csv_reader.hpp"
#include "se/xlsx_reader.hpp"
#include "se/json_reader.hpp"
namespace se {
    std::unique_ptr<DocumentReader> create_reader(const std::filesystem::path& path) {
        std::string exten = path.extension().string();

        if (exten == ".csv") {
            return std::make_unique<CsvReader>();
        }
        if (exten == ".json") {
            return std::make_unique<JsonReader>();
        }
        if (exten == ".xlsx") {
            return std::make_unique<XlsxReader>();
        }
        throw std::invalid_argument("Неизвестное расширение " + exten);
    }
}