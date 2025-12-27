#define TOKEN_DEF
#include "tokens.hpp"

std::ostream& operator<<(std::ostream& os, const EOF_TOKEN& _) {
    os << "EOF  null";
    return os;
}