#include <iostream>
#include "se/document.hpp"

int main() {
    se::Document docs{"data/pets.csv", "Cat and milk", "The cat drinks milk"};
    std::cout << docs.get_filename() << " " << docs.title_;
    return 0;
}