#undef NDEBUG
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <filesystem>
#include <cassert>
#include "se/document.hpp"
#include "se/formats.hpp"
#include "se/csv_reader.hpp"
#include "se/json_reader.hpp"
#include "se/xlsx_reader.hpp"

void for_test_any(const std::vector<se::Document>& docs) {
    assert(docs.size() == 2);
    assert(docs[0].title_ == "Cat and milk");
    assert(docs[1].title_ == "Walk");
    assert(docs[0].content_ == "The cat drinks milk, then the cat sleeps. And again the cat asks for milk!");
    assert(docs[1].content_ == "The dog walks in the yard and the cat watches the dog from the window.");
}

void test_csv() {
    std::filesystem::path path_ = std::filesystem::path(TEST_DATA_DIR) / "pets.csv";
    for_test_any(se::CsvReader().read(path_));
}

void test_json() {
    std::filesystem::path path_ = std::filesystem::path(TEST_DATA_DIR) / "pets.json";
    for_test_any(se::JsonReader().read(path_));
}

void test_xlsx() {
    std::filesystem::path path_ = std::filesystem::path(TEST_DATA_DIR) / "pets.xlsx";
    for_test_any(se::XlsxReader().read(path_));
}

void test_create_reader() {
    std::filesystem::path path_ = std::filesystem::path(TEST_DATA_DIR) / "pets.csv";
    for_test_any(se::create_reader(path_)->read(path_));
}

void test_unknown() {
    bool flag = false;
    try {
        std::filesystem::path path_ = std::filesystem::path(TEST_DATA_DIR) / "pets.pdf";
        se::create_reader(path_);
    } catch (std::exception& e) {
        flag = true;
    }
    assert(flag);
}

void test_nonexist() {
    bool flag = false;
    try {
        std::filesystem::path path_ = std::filesystem::path(TEST_DATA_DIR) / "nonexist.csv";
        se::CsvReader().read(path_);
    } catch (std::exception& e) {
        flag = true;
    }
    assert(flag);
}

int main() {
    test_csv();
    test_json();
    test_xlsx();
    test_create_reader();
    test_unknown();
    test_nonexist();
    std::cout << "test_formats прошел";
    return 0;
}