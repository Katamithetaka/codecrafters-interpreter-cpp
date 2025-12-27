#pragma once

#include "tokens.hpp"
#include <vector>

struct Scanner {
    std::vector<Token> tokens;
    
    Scanner() = default;
};

void scan(Scanner&, const std::string& file_content);
// utility to print the scanner out
void dump_scanner(const Scanner&);