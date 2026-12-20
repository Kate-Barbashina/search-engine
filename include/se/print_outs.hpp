#pragma once
#include <iostream>
#include <iomanip>
#include "se/document.hpp"
#include "se/tokenizer.hpp"
#include "se/relevancy_search.hpp"
#include "se/spellchecker.hpp"

namespace se {
    void print_res(std::ostream& out, const std::vector<Document>& docs, const std::vector<std::string>& input, const std::vector<se::Relevance>& results);
}