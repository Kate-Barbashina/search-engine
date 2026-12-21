#undef NDEBUG 
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "se/tokenizer.hpp"

void testTokenizerSplitsPunctuation() {
    std::vector<std::string> expected{"self", "defined", "isnt", "it"};
    assert(se::tokenize("Self-defined, isn't it?") == expected);
}

void first_test() {
    std::vector<std::string> expected{"it", "went", "pretty", "well", "001"};
    assert(se::tokenize("IT went PRETTY well 001") == expected);
}

void second_test() {
    std::vector<std::string> expected{};
    assert(se::tokenize("") == expected);
}

void third_test() {
    std::vector<std::string> expected{"wasnt", "winterable"};
    assert(se::tokenize("wasn't\"winterable\"") == expected);
}

void fourth_test() {
    std::vector<std::string> expected{};
    assert(se::tokenize(".,.,.,.") == expected);
}

void fifth_test() {
    std::vector<std::string> expected{"youre", "are", "ox11", "xx"};
    assert(se::tokenize("You're! ArE ox11.,XX") == expected);
}


int main() {
    testTokenizerSplitsPunctuation();
    first_test();
    second_test();
    third_test();
    fourth_test();
    fifth_test();
    std::cout << "test_tokenizer прошел";
    return 0;
}