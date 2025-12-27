#include "scanner.hpp"
#include "tokens.hpp"
#include <cctype>
#include <iostream>

void error_message(size_t line_number, const::std::string& error) {
    std::cerr << "[line " << line_number << "] Error: " << error << std::endl;    
}

bool scan_string(Scanner& scanner, const char*& ptr) {
    ++ptr;

    bool found_end = false;
    std::string value = "";
    while(*ptr) {
        if(*ptr == '"') {
            found_end = true;
            break;
        }
        value.push_back(*ptr);
        ++ptr;
    }

    if(found_end) {
        scanner.tokens.push_back(STRING {
            .raw = '"' + value + '"',
            .value = value
        });
    }

    return found_end;
}

void scan_number(Scanner& scanner, const char*& ptr) {

    std::string value = "";
    while(*ptr) {
        if(*ptr != '.' && !std::isdigit(*ptr)) {
            break;
        }
        value.push_back(*ptr);
        ++ptr;
    }

    scanner.tokens.push_back(NUMBER {
        .raw = value,
        .value = std::stod(value)
    });

}

bool scan(Scanner& scanner, const std::string& file_content) {
    auto ptr = file_content.data();
    size_t line_number = 1;

    bool lexical_error = false;
    while(*ptr) {
        auto& c = *ptr;
        switch(c) {
            case '\n': ++line_number; break;
            case '(': scanner.tokens.push_back(LEFT_PAREN{}); break;
            case ')': scanner.tokens.push_back(RIGHT_PAREN{}); break;
            case '{': scanner.tokens.push_back(LEFT_BRACE{}); break;
            case '}': scanner.tokens.push_back(RIGHT_BRACE{}); break;
            case '+': scanner.tokens.push_back(PLUS{}); break;
            case '-': scanner.tokens.push_back(MINUS{}); break;
            case '*': scanner.tokens.push_back(STAR{}); break;
            case ';': scanner.tokens.push_back(SEMICOLON{}); break;
            case '.': scanner.tokens.push_back(DOT{}); break;
            case ',': scanner.tokens.push_back(COMMA{}); break;
            case '/':  {
                if((*(ptr + 1) == '/')) {
                    while(*ptr && *(ptr + 1) && *(ptr + 1) != '\n') ++ptr;
                }
                else {    
                    scanner.tokens.push_back(SLASH{}); 
                }
                break;
            }
            case '=': {
                if (*(ptr + 1) == '=') {
                    scanner.tokens.push_back(EQUAL_EQUAL{});
                    ++ptr;
                } else {
                    scanner.tokens.push_back(EQUAL{});
                }
                break;
            }
            case '!': {
                if (*(ptr + 1) == '=') {
                    scanner.tokens.push_back(BANG_EQUAL{});
                    ++ptr;
                } else {
                    scanner.tokens.push_back(BANG{});
                }
                break;
            }
            case '<': {
                if (*(ptr + 1) == '=') {
                    scanner.tokens.push_back(LESS_EQUAL{});
                    ++ptr;
                } else {
                    scanner.tokens.push_back(LESS{});
                }
                break;
            }
            case '>': {
                if (*(ptr + 1) == '=') {
                    scanner.tokens.push_back(GREATER_EQUAL{});
                    ++ptr;
                } else {
                    scanner.tokens.push_back(GREATER{});
                }
                break;
            }
            case '"': {
                if(!scan_string(scanner, ptr)) {
                    error_message(line_number, "Unterminated string.");
                    lexical_error = true;
                    goto eof;
                }
                break;
            }          
            default: {
                if(std::isdigit(c)) {
                    scan_number(scanner, ptr);
                    continue;
                }
                if (std::isspace(c)) {
                    ++ptr;
                    continue;
                }
                error_message(line_number, std::string("Unexpected character: ") + c);
                lexical_error = true;
            }
        }
        ++ptr;
    }

    eof: 
    scanner.tokens.push_back(EOF_TOKEN{});

    return lexical_error;
}


// utility to print the scanner out
void dump_scanner(const Scanner& scanner) {
    for (auto& token : scanner.tokens) {
        std::cout << token << std::endl; 
    }
}