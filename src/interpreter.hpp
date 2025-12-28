#pragma once
#include "expression.hpp"
#include "statement.hpp"
#include <vector>
#include <unordered_map>


struct Interpreter {
    std::unordered_map<std::string, ValueType> global_variables;

    void declare_variable(std::string key, ValueType value);
    EvaluateResult get_identifier(std::string key);
};

bool run(Interpreter& interpreter, const std::vector<Statement>&);