#include "scanner.hpp"
#include "tokens.hpp"
#include <iostream>


bool scan(Scanner& scanner, const std::string& file_content) {
    auto begin = file_content.data();
    size_t line_number = 1;

    bool lexical_error = false;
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
            case '=': {
                if (*(begin + 1) == '=') {
                    scanner.tokens.push_back(EQUAL_EQUAL{});
                    ++begin;
                } else {
                    scanner.tokens.push_back(EQUAL{});
                }
                break;
            }
            case '\n': ++line_number; break;
            default: {
                if (std::isspace(c)) {
                    continue;
                }
                std::cerr << "[line " << line_number << "] " "Error: Unexpected character: " << c << std::endl;
                lexical_error = true;
            }
        }
        ++begin;
    }

    scanner.tokens.push_back(EOF_TOKEN{});

    return lexical_error;
}


// utility to print the scanner out
void dump_scanner(const Scanner& scanner) {
    for (auto& token : scanner.tokens) {
        std::cout << token << std::endl; 
    }
}