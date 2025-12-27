#pragma once

#include "tokens.hpp"
#include <memory>
#include <variant>
#include <string>
#include <vector>

struct Expression;

enum class OpType {
    PLUS,
    MINUS,
    STAR,
    SLASH,
    EQUAL_EQUAL,
    BANG_EQUAL,
    LESS_EQUAL,
    LESS,
    GREATER_EQUAL,
    GREATER,
};

enum class UnaryOp {
    MINUS,
    BANG
};

struct BinaryExpression {
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
    OpType op;
};

struct UnaryExpression {
    UnaryOp op;
    std::unique_ptr<Expression> expression;
};

struct Grouping {
    std::unique_ptr<Expression> expression;
};

struct Literal {
    std::variant<std::string, double, bool, std::nullptr_t> value;
};

struct Expression {

    std::variant<BinaryExpression, UnaryExpression, Grouping, Literal> expr;

    Expression(){}

    Expression(const Literal& literal) {
        expr = literal;
    }

    Expression(UnaryExpression&& literal) {
        expr = std::move(literal);
    }

    Expression(Grouping&& grouping) {
        expr = std::move(grouping);
    }

    Expression(BinaryExpression&& expression) {
        expr = std::move(expression);
    }

};

std::ostream& operator<<(std::ostream& os, const BinaryExpression&);
std::ostream& operator<<(std::ostream& os, const UnaryExpression&);
std::ostream& operator<<(std::ostream& os, const OpType&);
std::ostream& operator<<(std::ostream& os, const UnaryOp&);
std::ostream& operator<<(std::ostream& os, const Literal&);
std::ostream& operator<<(std::ostream& os, const Grouping&);
std::ostream& operator<<(std::ostream& os, const Expression&);



struct Parser {
    std::vector<Expression> expr;
};


bool parse(Parser& parser, const std::vector<Token>& tokens);
void dump_parser(const Parser& parser);