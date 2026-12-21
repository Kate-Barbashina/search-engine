#undef NDEBUG
#include <iostream>
#include <string>
#include <vector>
#include <cstddef> 
#include <cassert>
#include "se/document.hpp"
#include "se/formats.hpp"
#include "se/relevancy_search.hpp"

std::vector<se::Document> docs = {
    {"first.csv", "Y and W", "Y W went to W with V"}, 
    {"second.json", "Tets plus Ties", "Vec goes to Ties because of workload and lack of ties"}, 
    {"third.xlsx", "Blueberry", "Erika met Emily to taste Blueberries but encountered Ties and lost all ties sense"}};

void test_dupes() {
    std::vector<std::string> query = {"cat", "dog", "brown", "cat", "brown"};
    std::vector<std::string> nodupes_quey = {"cat", "dog", "brown"};
    assert(se::remove_dupes(query) == nodupes_quey);
}

void test_rel_search() {
    std::vector<se::Relevance> results = se::rel_search(docs, {"ties", "cat", "y"});
    assert(results.size() == 3);
    assert(results[0].file_id == 1);
    assert(results[0].token_cnt == 11);
    std::vector<std::size_t> expected = {2, 0, 0};
    assert(results[0].token_sum == expected);
    assert(results[0].total_sum == 2);
}

void test_stable_sort() {
    std::vector<se::Relevance> results = se::rel_search(docs, {"ties", "cat", "y"});
    assert(results.size() == 3);
    assert(results[0].file_id == 1);
    assert(results[1].file_id == 2);   
    assert(results[2].file_id == 0);
}

void test_without_token() {
    std::vector<se::Relevance> results = se::rel_search(docs, {"ties", "cat"});
    assert(results.size() == 2);
}

void test_topping() {
    std::vector<se::Document> docs_top = {
    {"first.csv", "First", "who is first, comes second"}, 
    {"second.json", "Tj", "after two goes three, that's who is second second!"}, 
    {"third.xlsx", "Bee", "can you reach the finish line?"}};
    std::vector<se::Relevance> results = se::rel_search(docs_top, {"who", "second"});
    se::topping(results, 8);
    assert(results.size() == 2);
    se::topping(results, 2);
    assert(results.size() == 2);
    se::topping(results, 1);
    assert(results.size() == 1);
    std::vector<std::size_t> exp = {1, 2};
    assert(results[0].file_id == 1);
    assert(results[0].token_cnt == 9);
    assert(results[0].token_sum == exp);
    assert(results[0].total_sum == 3);
}

int main() {
    test_dupes();
    test_rel_search();
    test_stable_sort();
    test_without_token();
    test_topping();
    std::cout << "test_search прошел";
    return 0;
}