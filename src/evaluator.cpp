#include "expression.hpp"
#include "interpreter.hpp"
#include "value.hpp"
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <ios>
#include <variant>



EvaluateResult BinaryExpression::evaluate(Interpreter* _) const {
    auto l = left->evaluate(_);
    auto r = right->evaluate(_);

    return l.apply(op, r);
}


std::vector<std::string> BinaryExpression::get_identifiers() const {
    std::vector<std::string> return_val;

    auto l = left->get_identifiers();
    auto r = right->get_identifiers();

    return_val.insert(return_val.end(), l.begin(), l.end());
    return_val.insert(return_val.end(), r.begin(), r.end());

    return return_val;
}


EvaluateResult UnaryExpression::evaluate(Interpreter* _) const {
    auto r = expression->evaluate(_);
    return r.apply(op);
}

std::vector<std::string> UnaryExpression::get_identifiers() const {
    return expression->get_identifiers();
}

EvaluateResult Literal::evaluate(Interpreter* _) const {
    return EvaluateResult {
        .value = value,
        .state = EvaluateResultState::Ok
    };
}

std::vector<std::string> Literal::get_identifiers() const {
    return {};
}

EvaluateResult Grouping::evaluate(Interpreter* _) const {
    return expression->evaluate(_);
}

std::vector<std::string> Grouping::get_identifiers() const {
    return expression->get_identifiers();
}

EvaluateResult EvaluateResult::apply(UnaryOp op) {


    if(is_error()) { return *this; }

    switch(op) {
        case UnaryOp::MINUS:
            if(!std::holds_alternative<double>(value)) {
                return error("Unary operator '-' requires a number");
            }
            else {
                return EvaluateResult {
                    .value = -std::get<double>(value),
                    .state = EvaluateResultState::Ok,
                };
            }
        case UnaryOp::BANG:
            if(std::holds_alternative<std::nullptr_t>(value)) {
                return EvaluateResult {
                    .value = true,
                    .state = EvaluateResultState::Ok
                };
            }
            else if(std::holds_alternative<bool>(value)) {
                return EvaluateResult {
                    .value = !std::get<bool>(value),
                    .state = EvaluateResultState::Ok
                };
            }
            else {
                return EvaluateResult {
                    .value = false,
                    .state = EvaluateResultState::Ok
                };
            }
    }

    return error("Unknown unary operator (unreachable)");
}


EvaluateResult EvaluateResult::apply(OpType op, EvaluateResult& ev) {

    if(is_error()) { return *this; }
    if(ev.is_error()) { return ev; }

    switch(op) {
        case OpType::MINUS:
            if(!std::holds_alternative<double>(value) || !std::holds_alternative<double>(ev.value)) {
                return error("Operands must both be numbers");
            }
            else {
                return EvaluateResult {
                    .value = std::get<double>(value) - std::get<double>(ev.value),
                    .state = EvaluateResultState::Ok
                };
            }
        case OpType::PLUS:
            if(value.index() != ev.value.index()) {
                return error("Operands for '+' must both be numbers or both be strings");
            }

            if(std::holds_alternative<double>(value)) {
                return EvaluateResult {
                    .value = std::get<double>(value) + std::get<double>(ev.value),
                    .state = EvaluateResultState::Ok
                };
            }
            else if(std::holds_alternative<std::string>(value)) {
                return EvaluateResult {
                    .value = std::get<std::string>(value) + std::get<std::string>(ev.value),
                    .state = EvaluateResultState::Ok
                };
            }
            else {
                return error("Operands for '+' must both be numbers or both be strings");
            }
        case OpType::STAR:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return error("Operands for '*' must both be numbers");
            }

            return EvaluateResult {
                .value = std::get<double>(value) * std::get<double>(ev.value),
                .state = EvaluateResultState::Ok
            };
        case OpType::SLASH:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return error("Operands for '/' must both be numbers");

            }

            return EvaluateResult {
                .value = std::get<double>(value) / std::get<double>(ev.value),
                .state = EvaluateResultState::Ok
            };
        case OpType::EQUAL_EQUAL:
            return EvaluateResult {
                .value = value == ev.value,
                .state = EvaluateResultState::Ok
            };
        case OpType::BANG_EQUAL:
            return EvaluateResult {
                .value = value != ev.value,
                .state = EvaluateResultState::Ok
            };
        case OpType::GREATER:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return error("Operands for '>' must both be numbers");

            }

            return EvaluateResult {
                .value = std::get<double>(value) > std::get<double>(ev.value),
                .state = EvaluateResultState::Ok
            };
        case OpType::LESS:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return error("Operands for '<' must both be numbers");

            }

            return EvaluateResult {
                .value = std::get<double>(value) < std::get<double>(ev.value),
                .state = EvaluateResultState::Ok
            };
        case OpType::GREATER_EQUAL:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return error("Operands for '>=' must both be numbers");

            }

            return EvaluateResult {
                .value = std::get<double>(value) >= std::get<double>(ev.value),
                .state = EvaluateResultState::Ok
            };
        case OpType::LESS_EQUAL:
            if(value.index() != ev.value.index() || !std::holds_alternative<double>(value)) {
                return error("Operands for '<=' must both be numbers");

            }

            return EvaluateResult {
                .value = std::get<double>(value) <= std::get<double>(ev.value),
                .state = EvaluateResultState::Ok
            };
    }


    return error("Invalid binary operator (unreachable)");
}

std::ostream& operator<<(std::ostream& os, const EvaluateResult& ev) {
    if(ev.is_error()) return os;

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
    if(std::holds_alternative<StateFnPtr>(ev.value)) {
        return os << "<fn " << std::get<StateFnPtr>(ev.value)->name << ">";
    }
    if(std::holds_alternative<ClassPtr>(ev.value)) {
        return os << "" << std::get<ClassPtr>(ev.value)->name << "";
    }
    if(std::holds_alternative<ClassInstancePtr>(ev.value)) {
        return os << "" << std::get<ClassInstancePtr>(ev.value)->base_class->name << " instance";
    }

    return os;
}

EvaluateResult Identifier::evaluate(Interpreter* interpreter) const {
    if(interpreter) {
        auto result = interpreter->get_identifier(this->name);
        if(!result) return EvaluateResult::error("Unknown identifier " + this->name);
        return EvaluateResult {
            .value = result.value(),
            .state = EvaluateResultState::Ok,
        };
    }
    else {
        return EvaluateResult::error("Tried to fetch identifier without a interpreter instance.");
    }
}

std::vector<std::string> Identifier::get_identifiers() const {
    return {name};
}

EvaluateResult AssignmentExpression::evaluate(Interpreter* interpreter) const {
    if(interpreter) {
        auto right = this->right->evaluate(interpreter);
        if(right.is_error()) return right;
        auto result = interpreter->assign_identifier(std::get<Identifier>(this->left->expr).name, std::move(right.value));
        if(!result) return EvaluateResult::error("Unknown identifier " + std::get<Identifier>(this->left->expr).name);
        return EvaluateResult {
            .value = result.value(),
            .state = EvaluateResultState::Ok,
        };
    }
    else {
        return EvaluateResult::error("Tried to assign to identifier without a interpreter instance.");
    }
}
std::vector<std::string> AssignmentExpression::get_identifiers() const {
    std::vector<std::string> v = left->get_identifiers();
    auto l = left->get_identifiers();
    v.insert(v.end(), l.begin(), l.end());
    return v;
}


EvaluateResult OrExpression::evaluate(Interpreter* interpreter) const {
    auto left = this->left->evaluate(interpreter);
    if(left.is_error()) return left;
    auto left_truthy = left.apply(UnaryOp::BANG);
    if(left_truthy.is_error() || !std::holds_alternative<bool>(left_truthy.value)) return left_truthy;
    if(!std::get<bool>(left_truthy.value)) { return left; }
    else { return right->evaluate(interpreter); }
}

std::vector<std::string> OrExpression::get_identifiers() const {
    std::vector<std::string> v = left->get_identifiers();
    auto l = left->get_identifiers();
    v.insert(v.end(), l.begin(), l.end());
    return v;
}

EvaluateResult AndExpression::evaluate(Interpreter* interpreter) const {
    auto left = this->left->evaluate(interpreter);
    if(left.is_error()) return left;
    auto left_truthy = left.apply(UnaryOp::BANG);
    if(left_truthy.is_error() || !std::holds_alternative<bool>(left_truthy.value)) return left_truthy;
    if(std::get<bool>(left_truthy.value)) { return left; }
    else { return right->evaluate(interpreter); }
}

EvaluateResult Super::evaluate(Interpreter* interpreter) const {
    auto left = Identifier {.name = "#__builtin__binded_this"}.evaluate(interpreter);
    if(left.is_error()) return left;
    if(!std::holds_alternative<ClassInstancePtr>(left.value)) {
        return EvaluateResult::error("Expected class instance to get value from");
    }
    auto ptr = std::get<ClassInstancePtr>(left.value);
    return EvaluateResult::ok(ptr->super(ptr));
}

EvaluateResult Get::evaluate(Interpreter* interpreter) const {
    auto left = this->lhs->evaluate(interpreter);
    if(left.is_error()) return left;
    if(!std::holds_alternative<ClassInstancePtr>(left.value)) {
        return EvaluateResult::error("Expected class instance to get value from");
    }

    auto& instance = std::get<ClassInstancePtr>(left.value);
    if(auto field = instance->fields.find(name); field != instance->fields.end()) {
        return EvaluateResult::ok(field->second);
    } else if(auto field = instance->get_method(name)) {
        return EvaluateResult::ok(field);
    }
    return EvaluateResult::error("Couldn't find value " + name + " in instance.");
}

EvaluateResult Set::evaluate(Interpreter* interpreter) const {
    auto left = this->lhs->evaluate(interpreter);
    if(left.is_error()) return left;
    if(!std::holds_alternative<ClassInstancePtr>(left.value)) {
        return EvaluateResult::error("Expected class instance to set value to");
    }

    auto& instance = std::get<ClassInstancePtr>(left.value);
    auto right = this->rhs->evaluate(interpreter);
    if(right.is_error()) return right;
    instance->fields.insert_or_assign(name, right.value);
    return EvaluateResult::ok(right.value);
}

std::vector<std::string> Get::get_identifiers() const {
    auto left = lhs->get_identifiers();

    return left;
}

std::vector<std::string> Set::get_identifiers() const {
    std::vector<std::string> v = lhs->get_identifiers();
    auto l = rhs->get_identifiers();
    v.insert(v.end(), l.begin(), l.end());
    return v;
}


std::vector<std::string> AndExpression::get_identifiers() const {
    std::vector<std::string> v = left->get_identifiers();
    auto l = right->get_identifiers();
    v.insert(v.end(), l.begin(), l.end());
    return v;
}

EvaluateResult FunctionCall::evaluate(Interpreter* interpreter) const {
    std::variant<StateFnPtr, ClassPtr> ptr;
    if (std::holds_alternative<Identifier>(this->expression->expr)) {
        auto result = interpreter->get_identifier(std::get<Identifier>(this->expression->expr).name);
        if(result && std::holds_alternative<StateFnPtr>(result.value())) ptr = std::get<StateFnPtr>(result.value());
        else if(result && std::holds_alternative<ClassPtr>(result.value())) ptr = std::get<ClassPtr>(result.value());
        else return  EvaluateResult::error("Expected Function to call (could be invalid number of arguments)");
    }
    else {
        auto func = this->expression->evaluate(interpreter);
        if(func.is_error()) return func;
        if(std::holds_alternative<StateFnPtr>(func.value)) {
            ptr = std::get<StateFnPtr>(func.value);

        }
        else if(std::holds_alternative<ClassPtr>(func.value)) {
            ptr  = std::get<ClassPtr>(func.value);
        }
        else {
            return EvaluateResult::error("Expected Function to call");
        }
    }

    if(std::holds_alternative<ClassPtr>(ptr)) {
        return interpreter->create_class_instance(std::get<ClassPtr>(ptr), this->arguments);
    }
    else {
        return interpreter->call_function(std::get<StateFnPtr>(ptr), this->arguments);
    }
}

std::vector<std::string> FunctionCall::get_identifiers() const {
    std::vector<std::string> v = this->expression->get_identifiers();

    for(auto& left: this->arguments) {
        auto l = left.get_identifiers();
        v.insert(v.end(), l.begin(), l.end());
    }

    return v;
}
