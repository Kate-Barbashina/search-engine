#undef NDEBUG
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <sstream>
#include "se/document.hpp"
#include "se/print_outs.hpp"
#include "se/relevancy_search.hpp"

void test_print_one() {
    std::vector<se::Document> docs = {{"first.csv", "A", "cat went to dog to have some milk"}};
    std::vector<std::string> input{"cat", "milk"};
    std::vector<se::Relevance> results = {{0, 8, {1, 1}, 2}};
    std::ostringstream out;
    se::print_res(out, docs, input, results);
    assert(out.str() == "1 first.csv - \"A\"\n cat: 1, milk: 1\n total: 2 of 8 tokens (25.00%)\n\n");
}

void test_print_empty() {
    std::vector<se::Document> docs = {{"first.csv", "A", "cat went to dog to have some milk"}};
    std::vector<std::string> input{"rick", "tick"};
    std::vector<se::Relevance> results = {};
    std::ostringstream out;
    se::print_res(out, docs, input, results);
    assert(out.str() == "ни одного токена запроса не нашлось ни в одном документе\n");
}

int main() {
    test_print_one();
    test_print_empty();
    std::cout << "test_print прошел";
    return 0;
}