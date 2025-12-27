#pragma once

#include <ostream>
#include <variant>


struct EOF_TOKEN {};
std::ostream& operator<<(std::ostream& os, const EOF_TOKEN& _);

struct NUMBER {
    std::string raw;
    double value; 
};
std::ostream& operator<<(std::ostream& os, const NUMBER& _);


#ifdef TOKEN_DEF

#include "tokens.def.hpp"

#undef TOKEN_DEF

#define TOKEN_NAME
typedef std::variant<
    #include "tokens.def.hpp"
    EOF_TOKEN
> Token;
#undef TOKEN_NAME

#define TOKEN_DEF
#else

#define TOKEN_PROTO
    #include "tokens.def.hpp"
#undef TOKEN_PROTO


#define TOKEN_NAME
typedef std::variant<
    #include "tokens.def.hpp"
    EOF_TOKEN
> Token;
#undef TOKEN_NAME


#endif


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