#pragma once
#include <cstddef>
#include <vector>
#include <string>
#include "se/document.hpp"
namespace se {
    struct Relevance {
        std::size_t file_id;
        std::size_t token_cnt;
        std::vector<std::size_t> token_sum;
        std::size_t total_sum;
    };
    std::vector<std::string> remove_dupes(const std::vector<std::string>& tokens);
    std::vector<Relevance> rel_search(const std::vector<Document>& file, const std::vector<std::string>& new_tokens);
    void topping(std::vector<Relevance>& result, std::size_t top);
}