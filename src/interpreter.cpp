#include "interpreter.hpp"
#include "statement.hpp"
#include <iostream>

bool run(const ExpressionStatement& statement) {
    auto result = statement.evaluate();
    return result.is_error;
}

bool run(const PrintStatement& statement) {
    auto result = statement.evaluate();
    if(result.is_error) return result.is_error;
    std::cout << result << std::endl;
    return false;
}

bool run(const Statement& statement) {
    return std::visit([](auto& v) {
        return run(v);
    }, statement.statement);
}

bool run(Interpreter& interpreter, const std::vector<Statement>& statements) {
    bool error = false;
    for(auto& statement: statements) {
        error = error || run(statement);
        if(error) {
            return error;
        }
    }

    return false;
}
