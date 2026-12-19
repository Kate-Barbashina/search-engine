#include <string>
#include <vector>
#include <map>
#include <cstddef>
#include <ostream>
#include <rapidfuzz/distance/Levenshtein.hpp>
#include "se/document.hpp"
#include "se/tokenizer.hpp"
#include "se/spellchecker.hpp"
#include "se/relevancy_search.hpp"
namespace se {
    Spellcheck::Spellcheck(const std::vector<Document>& files) {
        for (const Document& file : files) {
            for (const std::string& token : tokenize(file.content_)) {
                ++token_dict_[token];
            }
        }
    }
    std::string Spellcheck::checker(const std::string& token) const {
        std::string res = "";
        std::size_t dist_level = 3;
        std::size_t dens_mx = 0;
        if (token_dict_.find(token) != token_dict_.end()) {
            return token;
        }
        for (const auto& [key, value] : token_dict_) {
            std::size_t d_leven = rapidfuzz::levenshtein_distance(token, key, {1, 1, 1}, 2);
            if (d_leven <= 2) {
                if (d_leven == dist_level) {
                    dist_level = d_leven;
                    if (value > dens_mx) {
                        dens_mx = value;
                        res = key;
                    }
                } else if (d_leven < dist_level) {
                    dist_level = d_leven;
                    dens_mx = value;
                    res = key;
                }
            }
        }
        return res;
    }
    std::vector<std::string> cout_query(std::ostream& out, const Spellcheck& splch, const std::string& query) {
        std::vector<std::string> no_dupes_tok = remove_dupes(tokenize(query));
        std::vector<std::string> res;
        for (const auto& token : no_dupes_tok) {
            std::string outcome = splch.checker(token);
            if (outcome == "") {
                out << "удален токен " << token << "\n";
            } else if (outcome == token) {
                res.push_back(outcome);
            } else {
                out << "изменен токен " << token << " на " << outcome << "\n";
                res.push_back(outcome);
            }
        }
        std::vector<std::string> resend = remove_dupes(res);
        return resend;
    }
}