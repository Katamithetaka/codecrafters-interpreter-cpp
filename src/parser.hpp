#pragma once

#include "tokens.hpp"
#include "statement.hpp"
#include <vector>




struct Parser {
    std::vector<Statement> expr;
};

struct ParserState {
    size_t line;
    size_t index;
    const std::vector<Token>& tokens;
    bool is_in_global_scope;
};
std::variant<Expression, std::true_type> parse_expression(const std::vector<Token>& tokens);
bool parse(Parser& parser, const std::vector<Token>& tokens);
void dump_parser(const Parser& parser);
