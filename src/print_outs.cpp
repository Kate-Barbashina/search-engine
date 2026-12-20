#include <iostream>
#include <iomanip>
#include "se/document.hpp"
#include "se/tokenizer.hpp"
#include "se/relevancy_search.hpp"
#include "se/spellchecker.hpp"

namespace se {
    void print_res(std::ostream& out, const std::vector<Document>& docs, const std::vector<std::string>& input, const std::vector<se::Relevance>& results) {
        if (results.empty()) {
            out << "ни одного токена запроса не нашлось ни в одном документе" << "\n";
            return;
        }
        for (std::size_t i = 0; i < results.size(); ++i) {
            const Relevance& r = results[i];    
            const Document& t = docs[r.file_id];
            out << i + 1 << " " << t.get_filename() << " - \"" << t.title_ << "\"\n";
            out << " ";
            for (std::size_t j = 0; j < input.size(); ++j) {
                if (j > 0) {
                    out << ", ";
                }
                out << input[j] << ": " << r.token_sum[j];
            }
            out << "\n";
            double relevance_level = 100 * static_cast<double>(r.total_sum) / static_cast<double>(r.token_cnt);
            out << " total: " << r.total_sum << " of " << r.token_cnt << " tokens (" << std::fixed << std::setprecision(2) << relevance_level << "%)\n";

        }
        out << "\n";
    }
}