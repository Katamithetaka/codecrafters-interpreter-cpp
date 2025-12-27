#pragma once

#include <ostream>
#include <variant>

#ifdef TOKEN_DEF
#define EMPTY_VARIANT(x, token) struct x{}; \
std::ostream& operator<<(std::ostream& os, const x& _) {\
    return os << #x << " " << token << " " << "null";\
}

#define VARIANT(x, type) struct x { std::string raw; type value; }; \
std::ostream& operator<<(std::ostream& os, const x& _) {\
    return os << #x << " " << raw << " " << value;\
}
#else 
#define EMPTY_VARIANT(x, token) struct x{}; \
std::ostream& operator<<(std::ostream& os, const x& _);
#define VARIANT(x, type) struct x { std::string raw; type value; }; \
std::ostream& operator<<(std::ostream& os, const x& _);
#endif


EMPTY_VARIANT(LEFT_PAREN, '(')
EMPTY_VARIANT(RIGHT_PAREN, ')')

struct EOF_TOKEN {};
std::ostream& operator<<(std::ostream& os, const EOF_TOKEN& _);



typedef std::variant<LEFT_PAREN, RIGHT_PAREN, EOF_TOKEN> Token;

#ifdef TOKEN_DEF

std::ostream& operator<<(std::ostream& os, const Token& token) {
    std::visit([&os](const auto& t) {
        os << t;
    }, token);
    return os;
}

#else 

std::ostream& operator<<(std::ostream& os, const Token& token);

#endif