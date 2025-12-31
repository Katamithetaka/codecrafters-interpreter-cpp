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

    std::shared_ptr<Scope> scope = std::make_shared<GlobalScope>();


    bool pop_scope();
    void push_scope();

    EvaluateResult push_fn_scope(StateFn& function, const std::vector<Expression>& arguments) {
        scope = std::make_shared<FunctionScope>(function, function.closure, std::move(scope));
        for(size_t i = 0; i < arguments.size(); ++i) {
            auto& fun_param = function.parameters[i];
            auto argument = arguments[i].evaluate(this);
            if(argument.is_error()) return argument;
            scope->declare_identifier(fun_param, argument.value);
        }

        return EvaluateResult::ok();
    }





    EvaluateResult declare_identifier(std::string&& key, ValueType&& value);
    EvaluateResult declare_identifier(const std::string& key, const ValueType& value);
    OptionalRef<ValueType> get_identifier(const std::string& key);
    EvaluateResult call_function(StateFnPtr& fn, const std::vector<Expression>& args);
    OptionalRef<StateFnPtr> resolve_function(const std::string& key, size_t arguments_count);


    OptionalRef<ValueType> assign_identifier(const std::string& key, const ValueType& value);
};

bool run(Interpreter& interpreter, std::vector<Statement>&&);
