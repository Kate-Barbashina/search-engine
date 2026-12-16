#include <fstream>
#include <filesystem>
#include <string>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include "se/csv_reader.hpp"
namespace se {
void rstrip_el(std::string& s) {
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
}
std::vector<std::string> parse_el(const std::string& el) {
    std::vector<std::string> els;
    std::string s;
    bool flag_quotes = false;
    for (std::size_t i = 0; i < el.size(); ++i) {
        char c = el[i];
        if (!flag_quotes) {
            if (c == ',') {
                els.push_back(s);
                s.clear();
            } else if (c == '"' && s.empty()) {
                flag_quotes = true;
            } else {
                s += c;
            }
        } else {
            if (c == '"') {
                if (i + 1 < el.size() && el[i + 1] == '"') {
                    s += '"';
                    i += 1;
                } else {
                    flag_quotes = false;
                }
            } else {
                s += c;
            }
        }
    }
    els.push_back(s);
    if (flag_quotes == true) {
        throw std::invalid_argument("Не закрыта кавычка ");
    }
    return els;
}
std::vector<Document> CsvReader::read(const std::filesystem::path& path) const {
    std::vector<Document> result;
    std::ifstream file(path); 
    if (!file.is_open()) {
        throw std::invalid_argument("Не получается открыть файл " + path.string());
    }
    std::string first_el;
    if (!std::getline(file, first_el)) {
        throw std::invalid_argument("Не получается прочитать заголовок " + path.string());
    }
    rstrip_el(first_el);
    std::vector<std::string> header = parse_el(first_el);
    int title_id = -1;
    int content_id = -1;
    for (std::size_t i = 0; i < header.size(); ++i) {
        if (header[i] == "title") {
            title_id = i;
        } else if (header[i] == "content") {
            content_id = i;
        }
    }
    if (title_id == -1 || content_id == -1) {
        throw std::invalid_argument("В заголовке нет заголовка или контента в файле " + path.string());
    }
    std::string s;
    while (std::getline(file, s)) {
        rstrip_el(s);
        if (s.empty()) {
            continue;
        }
        std::vector<std::string> parsed_str = parse_el(s);
        if (parsed_str.size() <= static_cast<std::size_t>(std::max(title_id, content_id))) {
            throw std::invalid_argument("В строке файла " + path.string() + " недостаточно значений");
        }
        result.push_back(Document{path, std::move(parsed_str[title_id]), std::move(parsed_str[content_id])});
    }
    return result;
}

}