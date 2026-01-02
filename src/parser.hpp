#pragma once

#include "tokens.hpp"
#include "statement.hpp"
#include <vector>




struct Parser {
    std::vector<Statement> expr;
};

enum class ScopeState {
    GlobalScope,
    LocalScope,
    Class,
    DerivedClass,
};

enum class FunctionState {
    None,
    Function,
    Method,
    Initializer,
};

struct ParserState {
    size_t line;
    size_t index;
    const std::vector<Token>& tokens;
    ScopeState scope_state = ScopeState::GlobalScope;
    FunctionState function_state = FunctionState::None;

    constexpr bool is_in_global_scope() const { return scope_state == ScopeState::GlobalScope && function_state == FunctionState::None; };
    constexpr bool is_in_local_scope() const { return scope_state != ScopeState::GlobalScope || function_state != FunctionState::None; };
    constexpr bool is_in_class_scope() const { return scope_state == ScopeState::Class || scope_state == ScopeState::DerivedClass; };
    constexpr bool is_in_derived_class_scope() const { return scope_state == ScopeState::DerivedClass; };
    constexpr bool is_in_function() const { return function_state != FunctionState::None; };
    constexpr bool is_in_method() const { return function_state == FunctionState::Method || function_state == FunctionState::Initializer; };
    constexpr bool is_in_initializer() const { return function_state == FunctionState::Initializer; };

    std::vector<std::vector<std::string>> local_scope_variables;

};
std::variant<Expression, std::true_type> parse_expression(const std::vector<Token>& tokens);
bool parse(Parser& parser, const std::vector<Token>& tokens);
void dump_parser(const Parser& parser);
