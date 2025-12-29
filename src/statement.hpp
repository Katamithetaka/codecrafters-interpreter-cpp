#pragma once 

#include "expression.hpp"
#include <iostream>
#include <variant>
#include <vector>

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

struct Statement;

struct BlockStatement {
    std::vector<Statement> statements;
    EvaluateResult evaluate(Interpreter* i) const;
};

struct ConditionalStatement {
    std::unique_ptr<Statement> statement;
    Expression expression;
};

struct ConditionalChainStatement {
    std::vector<ConditionalStatement> statements;

    EvaluateResult evaluate(Interpreter* i) const;
};

struct Statement {
    std::variant<PrintStatement, ExpressionStatement, VariableDeclarationStatement, BlockStatement, ConditionalChainStatement> statement;

    Statement(){}

    Statement(PrintStatement p) {
        statement = std::move(p);
    }

    Statement(ExpressionStatement expr) {
        statement = std::move(expr);
    }

    Statement(VariableDeclarationStatement v) {
        statement = std::move(v);
    }

    Statement(BlockStatement v) {
        statement = std::move(v);
    }

    Statement(ConditionalChainStatement v) {
        statement = std::move(v);
    }
};

std::ostream& operator<<(std::ostream& os, const ExpressionStatement& statement);
std::ostream& operator<<(std::ostream& os, const PrintStatement& statement);
std::ostream& operator<<(std::ostream& os, const BlockStatement& statement);
std::ostream& operator<<(std::ostream& os, const VariableDeclarationStatement& statement);
std::ostream& operator<<(std::ostream& os, const Statement& statement);
std::ostream& operator<<(std::ostream& os, const ConditionalStatement& statement);
std::ostream& operator<<(std::ostream& os, const ConditionalChainStatement& statement);
