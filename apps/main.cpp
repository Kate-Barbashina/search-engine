#include <iostream>
#include "se/document.hpp"
#include "se/formats.hpp"
#include "se/json_reader.hpp"
#include "se/xlsx_reader.hpp"
#include "se/csv_reader.hpp"
#include "se/tokenizer.hpp"
#include "se/relevancy_search.hpp"
#include "se/spellchecker.hpp"
#include "se/print_outs.hpp"

int main() {
    std::vector<se::Document> docs = se::create_reader("data/pets.csv")->read("data/pets.csv");
    se::Spellcheck splch(docs);
    std::vector<std::string> neew_quar = se::cout_query(std::cout, splch, "Cat milc");
    std::vector<se::Relevance> results = se::rel_search(docs, neew_quar);
    se::topping(results, 2);
    se::print_res(std::cout, docs, neew_quar, results);
    return 0;
}