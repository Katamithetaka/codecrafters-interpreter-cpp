#pragma once 

#include "expression.hpp"
#include <iostream>
#include <variant>

struct PrintStatement {
    Expression expr;

    EvaluateResult evaluate(Interpreter* i) const {
        return expr.evaluate(i); 
    }
};

struct ExpressionStatement {
    Expression expr;

    EvaluateResult evaluate(Interpreter* i) const {
        return expr.evaluate(i); 
    }
};

struct VariableDeclarationStatement  {    
    Identifier identifier;
    Expression value; 

    EvaluateResult evaluate(Interpreter* i) const;
};


struct Statement {
    std::variant<PrintStatement, ExpressionStatement, VariableDeclarationStatement> statement;

    Statement(PrintStatement p) {
        statement = std::move(p);
    }

    Statement(ExpressionStatement expr) {
        statement = std::move(expr);
    }

    Statement(VariableDeclarationStatement v) {
        statement = std::move(v);
    }
};

std::ostream& operator<<(std::ostream& os, const ExpressionStatement& statement);
std::ostream& operator<<(std::ostream& os, const PrintStatement& statement);
std::ostream& operator<<(std::ostream& os, const VariableDeclarationStatement& statement);
std::ostream& operator<<(std::ostream& os, const Statement& statement);