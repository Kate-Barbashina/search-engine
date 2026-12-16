#include <string>
#include <vector>
#include "se/tokenizer.hpp"
namespace se {
    std::vector<std::string> tokenize(const std::string& strr) {
        std::vector<std::string> tokens;
        std::string s;
        for (std::size_t i = 0; i < strr.size(); ++i) {
            char c = strr[i];
            if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9' )) {
                s += c;
            } else if (c >= 'A' && c <= 'Z' ) {
                char looow = static_cast<char>(c - 'A' + 'a');
                s += looow;
            } else if (c == '\'') {
                continue;
            } else {
                if (!s.empty()) {
                    tokens.push_back(s);
                    s.clear();
                }
            }
        }
        if (!s.empty()) {
            tokens.push_back(s);
        }
        return tokens;
    }
}