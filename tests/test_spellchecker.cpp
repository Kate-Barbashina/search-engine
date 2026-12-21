#undef NDEBUG
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <sstream>
#include "se/document.hpp"
#include "se/spellchecker.hpp"

void test_checker_changed() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "window is full of sun"}, 
    {"second.json", "B", "sun is the most important star and people can see its full image from the window"}, 
    {"third.xlsx", "Blu", "windows are made of glass but no glass is made of window"}};
    se::Spellcheck splch(docs);
    std::string strr = splch.checker({"winddow"});
    assert(strr == "window");
}

void test_checker_exists() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "window is full of sun"}, 
    {"second.json", "B", "sun is the most important star and people can see its full image from the window"}, 
    {"third.xlsx", "Blu", "windows are made of glass but no glass is made of window"}};
    se::Spellcheck splch(docs);
    std::string strr = splch.checker({"window"});
    assert(strr == "window");
}

void test_checker_noexists() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "window is full of sun"}, 
    {"second.json", "B", "sun is the most important star and people can see its full image from the window"}, 
    {"third.xlsx", "Blu", "windows are made of glass but no glass is made of window"}};
    se::Spellcheck splch(docs);
    std::string strr = splch.checker({"kindooow"});
    assert(strr == "");
}

void test_distance_over_frequency() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "boys are playing with a toy because boys are 7 years old"}, 
    {"second.json", "B", "there would be no boys without toys"}, 
    {"third.xlsx", "Blu", "purple is the mix of red and blue"}};
    se::Spellcheck splch(docs);
    std::string strr = splch.checker({"koy"});
    assert(strr == "toy");
}

void test_frequency_when_same_Levenstein() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "it was so cold cold outside but we set a fire"}, 
    {"second.json", "B", "the gold can be mined but if it's not too cold"}};
    se::Spellcheck splch(docs);
    std::string strr = splch.checker({"told"});
    assert(strr == "cold");
}

void test_samee() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "mouse is not in the house"}, 
    {"second.json", "B", "the house mouse from Tom and Jerry is more popular than Tom"}};
    se::Spellcheck splch(docs);
    std::string strr = splch.checker({"youse"});
    assert(strr == "house");
}

void test_cout_query_corr() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "mouse is not in the house"}, 
    {"second.json", "B", "the house mouse from Tom and Jerry is more popular than Tom"}};
    se::Spellcheck splch(docs);
    std::ostringstream out;
    std::vector<std::string> res = se::cout_query(out, splch, "youse");
    assert(out.str() == "изменен токен youse на house\n");
}

void test_cout_query_del() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "mouse is not in the house"}, 
    {"second.json", "B", "the house mouse from Tom and Jerry is more popular than Tom"}};
    se::Spellcheck splch(docs);
    std::ostringstream out;
    std::vector<std::string> res = se::cout_query(out, splch, "xxyqqw");
    assert(out.str() == "удален токен xxyqqw\n");
}

void test_cout_query_dupe() {
    std::vector<se::Document> docs = {
    {"first.csv", "A", "mouse is not in the house"}, 
    {"second.json", "B", "the house mouse from Tom and Jerry is more popular than Tom"}};
    se::Spellcheck splch(docs);
    std::ostringstream out;
    std::vector<std::string> res = se::cout_query(out, splch, "louse house");
    std::vector<std::string> exp = {"house"};
    assert(res == exp);
    assert(out.str() == "изменен токен louse на house\n");
}

int main() {
    test_checker_changed();
    test_checker_exists();
    test_checker_noexists();
    test_distance_over_frequency();
    test_frequency_when_same_Levenstein();
    test_samee();
    test_cout_query_corr();
    test_cout_query_del();
    test_cout_query_dupe();
    std::cout << "test_spellchecker прошел";
    return 0;
}