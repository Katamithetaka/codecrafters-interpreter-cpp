#include "scanner.hpp"
#include "tokens.hpp"
#include <iostream>

void scan(Scanner& scanner, const std::string& file_content) {
    auto begin = file_content.data();
    while(*begin) {
        auto& c = *begin;
        switch(c) {
            case '(': scanner.tokens.push_back(LEFT_PAREN{}); break;
            case ')': scanner.tokens.push_back(RIGHT_PAREN{}); break;
            case '{': scanner.tokens.push_back(LEFT_BRACE{}); break;
            case '}': scanner.tokens.push_back(RIGHT_BRACE{}); break;
            case '+': scanner.tokens.push_back(PLUS{}); break;
            case '-': scanner.tokens.push_back(MINUS{}); break;
            case '/': scanner.tokens.push_back(SLASH{}); break;
            case '*': scanner.tokens.push_back(STAR{}); break;
            case ';': scanner.tokens.push_back(SEMICOLON{}); break;
            case '.': scanner.tokens.push_back(DOT{}); break;
            case ',': scanner.tokens.push_back(COMMA{}); break;

        }
        ++begin;
    }

    scanner.tokens.push_back(EOF_TOKEN{});
}


// utility to print the scanner out
void dump_scanner(const Scanner& scanner) {
    for (auto& token : scanner.tokens) {
        std::cout << token << std::endl; 
    }
}