#include "statement.hpp"

std::ostream& operator<<(std::ostream& os, const ExpressionStatement& statement) {
    return os << statement.expr;
}

std::ostream& operator<<(std::ostream& os, const PrintStatement& statement) {
    return os << "print " << statement.expr;
}

std::ostream& operator<<(std::ostream& os, const Statement& statement) {
    std::visit([&os](const auto& v) {
        os << v;
    }, statement.statement);

    return os;
}