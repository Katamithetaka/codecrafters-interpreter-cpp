#include "parser.hpp"
#include "tokens.hpp"
#include <cstddef>
#include <iomanip>
#include <ios>
#include <type_traits>
#include <variant>
#include <iostream>

#define __X_CONCAT_1(x,y) x ## y
#define __X_CONCAT(x,y) __X_CONCAT_1(x,y)

template <typename T>
struct __helper {  };

// extract the type from a declaration
// we use function-type magic to get that: typename __helper<void ( (declaration) )>::type
// declaration is "int &x" for example, this class template extracts "int"
template <typename T>
struct __helper<void (T)> {
    using type = std::remove_const_t<std::remove_reference_t<T>>;
};

#define variant_if(variant, declaration) \
    if (bool __X_CONCAT(variant_if_bool_, __LINE__) = true; auto * __X_CONCAT(variant_if_ptr_, __LINE__) = std::get_if<typename __helper<void ( (declaration) )>::type>(&(variant))) \
        for (declaration = * __X_CONCAT(variant_if_ptr_, __LINE__); __X_CONCAT(variant_if_bool_, __LINE__);  __X_CONCAT(variant_if_bool_, __LINE__) = false)

#define variant_switch(variant) if (auto &__variant_switch_v = (variant); true)
#define variant_case(x) variant_if(__variant_switch_v, x)

bool parse(Parser& parser, const std::vector<Token>& tokens) {
    size_t line_number = 0;

    auto ptr = tokens.begin();

    while(ptr != tokens.end()) {
        variant_switch(*ptr) {
            variant_case(TRUE _) {
                parser.expr.push_back(Expression {
                    .expr = Literal {
                    .value = true
                }});
            }
            variant_case(FALSE _) {
                parser.expr.push_back(Expression {
                    .expr = Literal {
                        .value = false
                    }
                });
            }
            variant_case(NIL _) {
                parser.expr.push_back(Expression {
                    .expr = Literal {
                        .value = nullptr
                    }
                });
            }
            variant_case(NUMBER _) {
                parser.expr.push_back(Expression {
                    .expr = Literal {
                        .value = _.value
                    }
                });
            }
            variant_case(STRING _) {
                parser.expr.push_back(Expression {
                    .expr = Literal {
                        .value = _.value
                    }
                });
            }
        }

        ++ptr;
    }


    return false;
}


std::ostream& operator<<(std::ostream& os, const BinaryExpression& expr) {
    return os << "(" << expr.op << " " << expr.left << " " << expr.right << ")";
}

std::ostream& operator<<(std::ostream& os, const UnaryExpression& expr) {
    return os << "(" << expr.op << " " << expr.expression;
}

std::ostream& operator<<(std::ostream& os, const OpType& op) {
    switch (op) {
        case OpType::PLUS: return os << '+';
        case OpType::MINUS: return os << '-';
        case OpType::STAR: return os << '*';
        case OpType::SLASH: return os << '/';
        case OpType::BANG_EQUAL: return os << "!=";
        case OpType::EQUAL_EQUAL: return os << "==";
        case OpType::GREATER_EQUAL: return os << ">=";
        case OpType::GREATER: return os << '>';
        case OpType::LESS: return os << '<';
        case OpType::LESS_EQUAL: return os << "<=";
    }

    return os;
}

std::ostream& operator<<(std::ostream& os, const UnaryOp& op) {
    switch (op) {
        case UnaryOp::MINUS: return os << '-';
        case UnaryOp::BANG: return os << '!';
    }

    return os;
}

std::ostream& operator<<(std::ostream& os, const Literal& literal) {
    variant_switch(literal.value) {
        variant_case(double v) {
            std::ostringstream tmp;
            tmp << std::setprecision(15) << std::defaultfloat << v;

            std::string s = tmp.str();
            if (s.find('.') == std::string::npos) {
                s += ".0";
            }
            return os << s;
        }
        variant_case(std::nullptr_t _) {
            return os << "nil";
        }
        variant_case(const std::string& v) {
            return os << v;
        }
        variant_case(bool v)  {
            return os << std::boolalpha << v;
        }
    }

    return os;
}
std::ostream& operator<<(std::ostream& os, const Grouping& g) {
    return os << "(" << g.expression << ")";
}
std::ostream& operator<<(std::ostream& os, const Expression& e) {
    std::visit([&os](const auto& t) {
        os << t;
    }, e.expr);
    return os;
}


void dump_parser(const Parser& parser) {
    for(auto& expr : parser.expr) {
        std::cout << expr << std::endl;
    }
}