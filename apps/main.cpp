#include <iostream>
#include "se/document.hpp"
#include "se/formats.hpp"
#include "se/json_reader.hpp"
#include "se/xlsx_reader.hpp"
#include "se/csv_reader.hpp"
#include "se/tokenizer.hpp"
#include "se/relevancy_search.hpp"
#include "se/spellchecker.hpp"

void print_out(const std::vector<se::Document>& docs, const std::string& strr, std::size_t top) {
    std::vector<std::string> no_dupes = se::remove_dupes(se::tokenize(strr));
    se::Spellcheck splch(docs);
    std::vector<std::string> neew_quar = se::cout_query(std::cout, splch, strr);
    std::vector<se::Relevance> results = se::rel_search(docs, neew_quar);
    se::topping(results, top);

    std::cout << "запрос " << strr << " - токены: ";
    for (const auto& t : no_dupes) {
        std::cout << t;
    }
    std::cout << "\n";
    if (results.empty()) {
        std::cout << "не найдено\n";
    }
    for (const auto& el : results) {
        const se::Document& doc = docs[el.file_id];
        for (std::size_t i = 0; i < el.token_sum.size(); ++i) {
            if (i > 0) {
                std::cout << ", ";
            }
            std::cout << neew_quar[i] << " : " << el.token_sum[i];
        }
        std::cout << " " << doc.get_filename() << " - " << doc.title_ << ": ";
        std::cout << "total " << el.total_sum << " of " << el.token_cnt << "\n";
    }
}

int main() {
    std::vector<se::Document> docs = se::create_reader("data/pets.csv")->read("data/pets.csv");
    // se::Document docs{"data/pets.csv", "Cat and milk", "The cat drinks milk"};
    // std::cout << docs.get_filename() << " " << docs.title_;
    print_out(docs, "Cat milk", 5);
    print_out(docs, "the", 5);
    print_out(docs, "dog cat", 10);
    print_out(docs, "cat cat milk", 7);
    print_out(docs, "ojdodjs", 10);
    print_out(docs, "Cat milk", 1);
    // for (const std::string ext : {"data/pets.csv", "data/pets.json", "data/pets.xlsx", "data/pets.pdf"}) {
    // try {
    //     for (const auto& doc : se::create_reader(ext)->read(ext)) {
    //         std::cout << doc.get_filename() << " " << doc.title_ << " " << doc.content_ << "\n";
    //     }
    // } catch (const std::exception& e) {
    //     std::cerr << ext << "\n";
    // }
    // }
    return 0;
}