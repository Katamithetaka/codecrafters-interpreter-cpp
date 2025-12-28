#pragma once 

#include "expression.hpp"
#include <variant>

struct PrintStatement {
    Expression expr;

    EvaluateResult evaluate() const {
        return expr.evaluate(); 
    }
};

struct ExpressionStatement {
    Expression expr;

    EvaluateResult evaluate() const {
        return expr.evaluate(); 
    }
};


struct Statement {
    std::variant<PrintStatement, ExpressionStatement> statement;

    Statement(PrintStatement p) {
        statement = std::move(p);
    }

    Statement(ExpressionStatement expr) {
        statement = std::move(expr);
    }

    EvaluateResult evaluate() const {
        return std::visit([](auto& s) { return s.evaluate(); }, statement);
    }
};

std::ostream& operator<<(std::ostream& os, const ExpressionStatement& statement);
std::ostream& operator<<(std::ostream& os, const PrintStatement& statement);
std::ostream& operator<<(std::ostream& os, const Statement& statement);