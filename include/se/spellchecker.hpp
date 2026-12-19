#pragma once
#include <string>
#include <vector>
#include <cstddef>
#include <ostream>
#include <map>
#include "se/document.hpp"
namespace se {
    class Spellcheck {
    private: 
        std::map<std::string, std::size_t> token_dict_;
    public:
        explicit Spellcheck(const std::vector<Document>& files);
        std::string checker(const std::string& token) const;
    };
    std::vector<std::string> cout_query(std::ostream& out, const Spellcheck& splch, const std::string& query);
}