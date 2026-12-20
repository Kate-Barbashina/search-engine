#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "se/document.hpp"
#include "se/formats.hpp"
#include "se/json_reader.hpp"
#include "se/xlsx_reader.hpp"
#include "se/csv_reader.hpp"
#include "se/tokenizer.hpp"
#include "se/relevancy_search.hpp"
#include "se/spellchecker.hpp"
#include "se/print_outs.hpp"

struct Args {
    std::string query;
    bool is_query = false;
    std::size_t top = 0;
    bool is_top = false;
    std::vector<std::string> docs;
};

Args parse_args(int arg_cnt, char* arg_vec[]) {
    Args obj;
    for (int i = 1; i < arg_cnt; ++i) {
        std::string arg = arg_vec[i];
        if (arg == "--query") {
            if (i + 1 < arg_cnt) {
                ++i;
                obj.query = arg_vec[i];
                obj.is_query = true;
            } else {
                throw std::runtime_error("после --query нет значения");
            }   
        } else if (arg == "--top") {
            if (i + 1 < arg_cnt) {
                ++i;
                std::string top_val = arg_vec[i];
                if (top_val == "") {
                    throw std::runtime_error("значение --top пусто");
                }
                for (char c : top_val) {
                    if (c < '0' || c > '9') {
                        throw std::runtime_error("значение --top - не подходит=(");
                    }
                }
                obj.top = std::stoul(arg_vec[i]);
                if (obj.top == 0) {
                    throw std::runtime_error("значение --top должно быть ненулевое");
                }
                obj.is_top = true;
            } else {
                throw std::runtime_error("после --top нет значения");
            }
        } else if (arg == "--docs") {
            while (i + 1 < arg_cnt) {
                std::string doc_val = arg_vec[i + 1];
                if (doc_val.substr(0, 2) == "--") {
                    break;
                }    
                ++i;
                obj.docs.push_back(doc_val);
            }
            if (obj.docs.empty()) {
                throw std::runtime_error("после --docs нет значения");
            }
        } else {
            throw std::runtime_error("неизвестный аргумент: " + arg);
        }
    }
    if (obj.docs.empty()) {
        throw std::runtime_error("не передали --docs");
    }
    if (!obj.is_query) {
        throw std::runtime_error("не передали --query");
    }
    return obj;
}

int main(int arg_cnt, char* arg_vec[]) {
    try {
        Args args = parse_args(arg_cnt, arg_vec);
        std::vector<se::Document> docs;
        for (const std::string& path : args.docs) {
            std::vector<se::Document> small_docs = se::create_reader(path)->read(path);
            docs.insert(docs.end(), small_docs.begin(), small_docs.end());
        }
        se::Spellcheck splch(docs);
        std::vector<std::string> neew_quar = se::cout_query(std::cout, splch, args.query);
        std::vector<se::Relevance> results = se::rel_search(docs, neew_quar);
        if (args.is_top) {
            se::topping(results, args.top);
        }
        se::print_res(std::cout, docs, neew_quar, results);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "ошибка: " << e.what() << "\n";
        return 1;
    }
}