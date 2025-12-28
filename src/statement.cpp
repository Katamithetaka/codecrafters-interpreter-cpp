#include "statement.hpp"
#include "expression.hpp"
#include "interpreter.hpp"

std::ostream& operator<<(std::ostream& os, const ExpressionStatement& statement) {
    return os << statement.expr;
}

std::ostream& operator<<(std::ostream& os, const PrintStatement& statement) {
    return os << "print " << statement.expr;
}

std::ostream& operator<<(std::ostream& os, const VariableDeclarationStatement& statement) {
    return os << "var " << statement.identifier.name << " = " << statement.value;
}


std::ostream& operator<<(std::ostream& os, const BlockStatement& block) {
    os << "{\n";
    for(auto& statement: block.statements) {
        os << "\t" << statement << "\n";
    }
    return os << "\n}";
}

std::ostream& operator<<(std::ostream& os, const ConditionalStatement& block) {
    return os << "if (" << block.expression << ") " << block.statement; 
}


std::ostream& operator<<(std::ostream& os, const ConditionalChainStatement& block) {
    for(size_t i = 0; i < block.statements.size(); ++i) {
        if(i == 0) {
            os << block.statements[i] << "\n";

        }
        else if(i != block.statements.size() - 1) {
            os << "else " << block.statements[i] << "\n";
        }
        else {
            os << "else " << block.statements[i].statement << "\n";
        }
        
    }

    return os;
}

std::ostream& operator<<(std::ostream& os, const Statement& statement) {
    std::visit([&os](const auto& v) {
        os << v;
    }, statement.statement);

    return os;
}

EvaluateResult VariableDeclarationStatement::evaluate(Interpreter* i) const {
    if(!i) {
        return EvaluateResult {
            .value = nullptr,
            .is_error = true,
        };
    }

    auto v = this->value.evaluate(i);
    if(v.is_error) return v;

    i->declare_variable(this->identifier.name, v.value);

    return EvaluateResult {
        .value = nullptr,
        .is_error = false
    };
}