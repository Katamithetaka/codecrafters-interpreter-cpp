#include "parser.hpp"
#include <cstddef>
#include <iomanip>
#include <ios>
#include <variant>

EvaluateResult BinaryExpression::evaluate() const {
    auto l = left->evaluate();
    auto r = right->evaluate();

    return l.apply(op, r);
}

EvaluateResult UnaryExpression::evaluate() const {
    auto r = expression->evaluate();
    return r.apply(op);
}

EvaluateResult Literal::evaluate() const {
    return EvaluateResult {
        .value = value,
        .is_error = false
    };
}

EvaluateResult Grouping::evaluate() const {
    return expression->evaluate();
}

EvaluateResult EvaluateResult::apply(UnaryOp op) {


    if(is_error) { return *this; }

    switch(op) {
        case UnaryOp::MINUS:     
            if(!std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .value = nullptr,
                    .is_error = true,
                };
            }
            else {
                return EvaluateResult {
                    .value = -std::get<double>(value),
                    .is_error = false,
                };
            }
        case UnaryOp::BANG: 
            if(std::holds_alternative<std::nullptr_t>(value)) {
                return EvaluateResult {
                    .value = true,
                    .is_error = false
                };
            }
            else if(std::holds_alternative<bool>(value)) {
                return EvaluateResult {
                    .value = !std::get<bool>(value),
                    .is_error = false
                };
            }
            else {
                return EvaluateResult {
                    .value = false,
                    .is_error = false
                };
            }
    }

    return EvaluateResult {
        .is_error = true,
    };
}


EvaluateResult EvaluateResult::apply(OpType op, EvaluateResult& ev) {

    if(is_error) { return *this; }
    if(ev.is_error) { return ev; }

    switch(op) {
        case OpType::MINUS:     
            if(!std::holds_alternative<double>(value) || !std::holds_alternative<double>(ev.value)) {
                return EvaluateResult {
                    .is_error = true
                };
            }
            else {
                return EvaluateResult {
                    .value = std::get<double>(value) - std::get<double>(ev.value),
                    .is_error = false
                };
            }
        case OpType::PLUS: 
            if(value.index() != ev.value.index()) {
                return EvaluateResult {
                    .is_error = true
                };
            }

            if(std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .value = std::get<double>(value) + std::get<double>(ev.value),
                    .is_error = false
                };
            }
            else if(std::holds_alternative<std::string>(value)) {
                return EvaluateResult {
                    .value = std::get<std::string>(value) + std::get<std::string>(ev.value),
                    .is_error = false
                };
            }
            else {
                return EvaluateResult {
                    .is_error = true
                };
            }
        case OpType::STAR:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .is_error = true
                };
            }

            return EvaluateResult {
                .value = std::get<double>(value) * std::get<double>(ev.value),
                .is_error = false
            };
        case OpType::SLASH:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .is_error = true
                };
            }

            return EvaluateResult {
                .value = std::get<double>(value) / std::get<double>(ev.value),
                .is_error = false
            };
        case OpType::EQUAL_EQUAL:
            return EvaluateResult {
                .value = value == ev.value,
                .is_error = false
            };
        case OpType::BANG_EQUAL:
            return EvaluateResult {
                .value = value != ev.value,
                .is_error = false
            };
        case OpType::GREATER:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .is_error = true
                };
            }

            return EvaluateResult {
                .value = std::get<double>(value) > std::get<double>(ev.value),
                .is_error = false
            };
        case OpType::LESS:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .is_error = true
                };
            }

            return EvaluateResult {
                .value = std::get<double>(value) < std::get<double>(ev.value),
                .is_error = false
            };
        case OpType::GREATER_EQUAL:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .is_error = true
                };
            }

            return EvaluateResult {
                .value = std::get<double>(value) >= std::get<double>(ev.value),
                .is_error = false
            };
        case OpType::LESS_EQUAL:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .is_error = true
                };
            }

            return EvaluateResult {
                .value = std::get<double>(value) <= std::get<double>(ev.value),
                .is_error = false
            };
    }


    return EvaluateResult {
        .is_error = true,
    };
}

std::ostream& operator<<(std::ostream& os, const EvaluateResult& ev) {
    if(ev.is_error) return os;

    if(std::holds_alternative<double>(ev.value)) {
        return os << std::setprecision(15) << std::defaultfloat << std::get<double>(ev.value);
    }
    if(std::holds_alternative<std::nullptr_t>(ev.value)) {
        return os << "nil";
    }
    if(std::holds_alternative<std::string>(ev.value)) {
        return os << std::get<std::string>(ev.value);
    }
    if(std::holds_alternative<bool>(ev.value)) {
        return os << std::boolalpha << std::get<bool>(ev.value);
    }

    return os;
}
