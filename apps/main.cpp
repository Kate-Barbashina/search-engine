#include <iostream>
#include "se/document.hpp"
#include "se/formats.hpp"
#include "se/json_reader.hpp"

int main() {
    // se::Document docs{"data/pets.csv", "Cat and milk", "The cat drinks milk"};
    // std::cout << docs.get_filename() << " " << docs.title_;
    for (const std::string ext : {"data/pets.csv", "data/pets.json", "data/pets.xlsx", "data/pets.pdf"}) {
    try {
        for (const auto& doc : se::create_reader(ext)->read(ext)) {
            std::cout << doc.get_filename() << " " << doc.title_ << " " << doc.content_ << "\n";
        }
    } catch (const std::exception& e) {
        std::cerr << ext << "\n";
    }
    }
    return 0;
}