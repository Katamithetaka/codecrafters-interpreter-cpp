#pragma once
#include <memory>
#include <vector>
#include "value.hpp"
#include "expression.hpp"
#include "statement.hpp"
#include "memory"

struct Interpreter {
    Interpreter() {

        scope->declare_identifier("clock", std::make_shared<ClockFunc>(scope));
    }

    std::shared_ptr<Scope> scope = std::make_shared<Scope>();


    bool pop_scope();
    void push_scope();

    void push_fn_scope(StateFn& function) {
        scope = std::make_shared<FunctionScope>(function, function.closure, std::move(scope));
    }





    ValueType& declare_identifier(std::string&& key, ValueType&& value);
    ValueType& declare_identifier(const std::string& key, const ValueType& value);
    OptionalRef<ValueType> get_identifier(const std::string& key);
    EvaluateResult call_function(StateFnPtr& fn, const std::vector<Expression>& args);
    OptionalRef<StateFnPtr> resolve_function(const std::string& key, size_t arguments_count);


    OptionalRef<ValueType> assign_identifier(const std::string& key, const ValueType& value);
};

bool run(Interpreter& interpreter, const std::vector<Statement>&);
