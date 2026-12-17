#include <cstddef>
#include <vector>
#include <string>
#include <algorithm>
#include "se/document.hpp"
#include "se/tokenizer.hpp"
#include "se/relevancy_search.hpp"
namespace se {
    std::vector<std::string> remove_dupes(const std::vector<std::string>& tokens) {
        std::vector<std::string> new_tokens;
        for (const auto& el : tokens) {
            if (std::find(new_tokens.begin(), new_tokens.end(), el) == new_tokens.end()) {
                new_tokens.push_back(el);
            }
        }
        return new_tokens;
    }
    bool is_more_relevant(const Relevance& first, const Relevance& second) {
        return first.total_sum > second.total_sum;
    }
    std::vector<Relevance> rel_search(const std::vector<Document>& files, const std::vector<std::string>& new_tokens) {
        std::vector<Relevance> result;
        for (std::size_t i = 0; i < files.size(); ++i) {
            const Document& doc = files[i];
            std::vector<std::string> tokens = tokenize(doc.content_);
            std::size_t cnt = 0;
            std::size_t total = 0;
            std::vector<std::size_t> token_sum;
            for (const std::string& token : new_tokens) {
                cnt = static_cast<std::size_t>(std::count(tokens.begin(), tokens.end(), token));
                total += cnt;
                token_sum.push_back(cnt);
            }
            if (total > 0) {
                result.push_back(Relevance{i, tokens.size(), token_sum, total});
            }
        }
        std::stable_sort(result.begin(), result.end(), is_more_relevant);
        return result;
    }
    void topping(std::vector<Relevance>& result, std::size_t top) {
        if (result.size() > top) {
            result.erase(result.begin() + top, result.end());
        }
    }
}