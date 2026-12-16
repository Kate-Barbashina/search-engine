#include <string>
#include <vector>
#include <memory>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include "se/document.hpp"
#include "se/json_reader.hpp"
using json = nlohmann::json;
namespace se{
    std::vector<Document> JsonReader::read(const std::filesystem::path& path) const {
        std::vector<Document> result;
        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::invalid_argument("Не получается открыть файл " + path.string());
        }
        json basee;
        try {
            basee = json::parse(file);
        } catch (const json::parse_error& e) {
            throw std::runtime_error("Не получается парсить файл " + path.string());
        }
        if (!basee.is_array()) {
            throw std::invalid_argument("Не разбирается файл " + path.string());
        }
        for (const auto& el : basee) {
            std::string title;
            std::string content; 
            if (!el.is_object()) {
                throw std::invalid_argument("Не разбирается файл " + path.string());
            }
            if (el.contains("title") && el.at("title").is_string()) {
                title = el.at("title").get<std::string>();
            } else {
                throw std::invalid_argument("В файле нет поля title");
            }
            if (el.contains("content") && el.at("content").is_string()) {
                content = el.at("content").get<std::string>();
            } else {
                throw std::invalid_argument("В файле нет поля content");
            }
            result.push_back({path, title, content});
        }
        return result;
    };
}