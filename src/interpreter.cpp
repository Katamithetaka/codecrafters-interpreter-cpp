#include "interpreter.hpp"
#include "expression.hpp"
#include "statement.hpp"
#include <iostream>

void Interpreter::declare_variable(std::string key, ValueType value) {
    global_variables.insert_or_assign(std::move(key), std::move(value));
}

EvaluateResult Interpreter::get_identifier(std::string key) {
    if(!global_variables.contains(key)) {
        return EvaluateResult  {
            .value = nullptr,
            .is_error = true,
        };
    }

    return EvaluateResult {
        .value = global_variables.at(key),
        .is_error = false
    };
}


bool run(Interpreter* interpreter, const ExpressionStatement& statement) {
    auto result = statement.evaluate(interpreter);
    return result.is_error;
}

bool run(Interpreter* interpreter, const PrintStatement& statement) {
    auto result = statement.evaluate(interpreter);
    if(result.is_error) return result.is_error;
    std::cout << result << std::endl;
    return false;
}

bool run(Interpreter* interpreter, const VariableDeclarationStatement& statement) {
    auto result = statement.value.evaluate(interpreter);
    if(result.is_error) return result.is_error;

    interpreter->declare_variable(statement.identifier.name, result.value);

    return false;
}

bool run(Interpreter* interpreter, const Statement& statement) {
    return std::visit([&](auto& v) {
        return run(interpreter, v);
    }, statement.statement);
}

bool run(Interpreter& interpreter, const std::vector<Statement>& statements) {
    bool error = false;
    for(auto& statement: statements) {
        error = error || run(&interpreter, statement);
        if(error) {
            return error;
        }
    }

    return false;
}
