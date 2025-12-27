#include "parser.hpp"
#include "tokens.hpp"
#include <cstddef>
#include <iomanip>
#include <ios>
#include <type_traits>
#include <variant>
#include <iostream>
#include <optional>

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

#define literal_cases(x) std::optional<Literal> x = {};\
variant_case(NUMBER _) x = Literal { .value = _.value }; \
variant_case(STRING _) x = Literal { .value = _.value }; \
variant_case(NIL _) x = Literal { .value = nullptr }; \
variant_case(TRUE _) x = Literal { .value = true }; \
variant_case(FALSE _) x = Literal { .value = false }; \

#define unary_operator_cases(x) std::optional<UnaryOp> x = {};\
variant_case(MINUS _) x = UnaryOp::MINUS;\
variant_case(BANG _) x = UnaryOp::BANG;

#define term_operator_cases(x) std::optional<OpType> x;\
variant_case(PLUS _) x = OpType::PLUS;\
variant_case(MINUS _) x = OpType::MINUS;\

#define factor_operator_cases(x) std::optional<OpType> x;\
variant_case(STAR _) x = OpType::STAR;\
variant_case(SLASH _) x = OpType::SLASH;\

#define comp_operator_cases(x) std::optional<OpType> x;\
variant_case(LESS _) x = OpType::LESS;\
variant_case(GREATER _) x = OpType::GREATER;\
variant_case(GREATER_EQUAL _) x = OpType::GREATER_EQUAL;\
variant_case(LESS_EQUAL _) x = OpType::LESS_EQUAL;

#define equality_operator_cases(x) std::optional<OpType> x;\
variant_case(EQUAL_EQUAL _) x = OpType::EQUAL_EQUAL;\
variant_case(BANG_EQUAL _) x = OpType::BANG_EQUAL;


#define binary_operator_cases(x) std::optional<OpType> x; variant_case(PLUS _) \
variant_case(STAR _) x = OpType::STAR;\
variant_case(SLASH _) x = OpType::SLASH;\
variant_case(EQUAL_EQUAL _) x = OpType::EQUAL_EQUAL;\
variant_case(BANG_EQUAL _) x = OpType::BANG_EQUAL;\
variant_case(LESS _) x = OpType::LESS;\
variant_case(GREATER _) x = OpType::GREATER;\
variant_case(GREATER_EQUAL _) x = OpType::GREATER_EQUAL;\
variant_case(LESS_EQUAL _) x = OpType::LESS_EQUAL;\

#define is_newline(token, x) bool x = false; {variant_switch(token) { variant_case(NEW_LINE _) { x = true; } } }

template<typename T, typename... Args>
bool check(const std::vector<Token>& tokens, size_t index) {
    if (index + 1 >= tokens.size())
        return false;

    if (std::holds_alternative<T>(tokens[index + 1]))
        return true;

    if constexpr (sizeof...(Args) > 0) {
        return check<Args...>(tokens, index);
    } else {
        return false;
    }
}

template<typename T, typename... Args>
bool match(const std::vector<Token>& tokens, size_t& index) {
    if(check<NEW_LINE>(tokens, index)) {
        ++index;
        return match<T, Args...>(tokens, index);
    }

    if(check<T, Args...>(tokens, index)) {
        ++index;
        return true;
    }
    else {
        return false;
    }
}





#define error_bail(token, message) error(token, message); return std::true_type{};

#define consume(tokens, index, token_type, message) if(index >= tokens.size() || !std::holds_alternative<token_type>(tokens[index])) {\
                if(index >= tokens.size()) {\
                    error_bail(EOF_TOKEN{}, message);\
                }\
                else {\
                    error_bail(tokens[index], message);\
                }\
            }\
            ++index;


#define early_bail(x, value) Expression x;\
    auto name_v = value;\
    if(std::holds_alternative<std::true_type>(name_v)) { return std::true_type(); } \
    else { x = std::move(std::get<Expression>(name_v)); }


void error(Token token, std::string message) {
    std::cerr << message << std::endl;
    std::cerr << "(Found: " << token << ")" << std::endl;
}

std::variant<Expression, std::true_type> primary(const std::vector<Token>& tokens, size_t& index);
std::variant<Expression, std::true_type> unary(const std::vector<Token>& tokens, size_t& index);
std::variant<Expression, std::true_type> factor(const std::vector<Token>& tokens, size_t& index);
std::variant<Expression, std::true_type> term(const std::vector<Token>& tokens, size_t& index);
std::variant<Expression, std::true_type> comparison(const std::vector<Token>& tokens, size_t& index);
std::variant<Expression, std::true_type> equality(const std::vector<Token>& tokens, size_t& index);

std::variant<Expression, std::true_type> expression(const std::vector<Token>& tokens, size_t& index) {
    return equality(tokens, index);
}

std::variant<Expression, std::true_type> equality(const std::vector<Token>& tokens, size_t& index) {
    
    early_bail(expr, comparison(tokens, index));

    while(true) {
        variant_switch(tokens[index]) {
            equality_operator_cases(equality_v);
            if(!equality_v) { goto equality_end; }
            ++index;
            early_bail(right, comparison(tokens, index));
            expr = BinaryExpression {
                .left = std::make_unique<Expression>(std::move(expr)),
                .right = std::make_unique<Expression>(std::move(right)),
                .op = equality_v.value()
            };
        }
    }

    equality_end:

    return expr;
}

std::variant<Expression, std::true_type> comparison(const std::vector<Token>& tokens, size_t& index) {

    early_bail(expr, term(tokens, index));

    while(true) {
        variant_switch(tokens[index]) {
            comp_operator_cases(comparison_v);
            if(!comparison_v) { goto comparison_end; }
            ++index;
            early_bail(right, term(tokens, index));
            expr = BinaryExpression {
                .left = std::make_unique<Expression>(std::move(expr)),
                .right = std::make_unique<Expression>(std::move(right)),
                .op = comparison_v.value()
            };
        }
    }

    comparison_end:

    return expr;
}

std::variant<Expression, std::true_type> term(const std::vector<Token>& tokens, size_t& index) {

    early_bail(expr, factor(tokens, index));

    while(true) {
        variant_switch(tokens[index]) {
            term_operator_cases(term_v);
            if(!term_v) { goto term_end; }
            ++index;
            early_bail(right, factor(tokens, index));
            expr = BinaryExpression {
                .left = std::make_unique<Expression>(std::move(expr)),
                .right = std::make_unique<Expression>(std::move(right)),
                .op = term_v.value()
            };
        }
    }

    term_end:

    return expr;
}


std::variant<Expression, std::true_type> factor(const std::vector<Token>& tokens, size_t& index) {

    early_bail(expr, unary(tokens, index));

    while(true) {
        variant_switch(tokens[index]) {
            factor_operator_cases(factor_v);
            if(!factor_v) { goto factor_end; }
            ++index;
            early_bail(right, unary(tokens, index));
            expr = BinaryExpression {
                .left = std::make_unique<Expression>(std::move(expr)),
                .right = std::make_unique<Expression>(std::move(right)),
                .op = factor_v.value()
            };
        }
    }

    factor_end:

    return expr;
}


std::variant<Expression, std::true_type> unary(const std::vector<Token>& tokens, size_t& index) {
    if (index >= tokens.size() || std::holds_alternative<EOF_TOKEN>(tokens[index])) {
        error_bail(EOF_TOKEN{}, "Expected unary");
    }

    variant_switch(tokens[index]) {
        unary_operator_cases(unary_v);
        if(unary_v) {
            ++index;
            early_bail(right, unary(tokens, index));

            return UnaryExpression {
                .op = unary_v.value(),
                .expression = std::make_unique<Expression>(std::move(right))
            };
        }
    }

    return primary(tokens, index);
}

std::variant<Expression, std::true_type> primary(const std::vector<Token>& tokens, size_t& index) {
    if (index >= tokens.size() || std::holds_alternative<EOF_TOKEN>(tokens[index])) {
        error_bail(EOF_TOKEN{}, "Expected primary");
    }

    variant_switch(tokens[index]) {
        literal_cases(literals);
        if(literals.has_value()) {
            ++index;
            return literals.value();
        }

        variant_case(LEFT_PAREN _) {
            ++index;
            early_bail(expr, expression(tokens, index));
            consume(tokens, index, RIGHT_PAREN, "Expected ')' after expression");
            return Grouping { 
                .expression = std::make_unique<Expression>(std::move(expr))
            };
        }

        error_bail(tokens[index], "Expected primary");
    }
}


bool parse(Parser& parser, const std::vector<Token>& tokens) {
    size_t line_number = 0;
    size_t index = 0;
    early_bail(expr, expression(tokens, index));
    parser.expr.push_back(std::move(expr));
    return false;
}


std::ostream& operator<<(std::ostream& os, const BinaryExpression& expr) {
    return os << "(" << expr.op << " " << *expr.left << " " << *expr.right << ")";
}

std::ostream& operator<<(std::ostream& os, const UnaryExpression& expr) {
    return os << "(" << expr.op << " " << *expr.expression << ")";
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
    return os << "(group " << *g.expression << ")";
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