#include <iostream>
#include "se/document.hpp"
#include "se/formats.hpp"
#include "se/json_reader.hpp"

int main() {
    // se::Document docs{"data/pets.csv", "Cat and milk", "The cat drinks milk"};
    // std::cout << docs.get_filename() << " " << docs.title_;
    try {
        auto reader = se::create_reader("data/pets.json");
        for (const auto& doc : reader->read("data/pets.json")) {
            std::cout << doc.get_filename() << " | " << doc.title_ << " | " << doc.content_ << "\n";
        }
        se::create_reader("data/pets.pdf"); 
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}