#undef EMPTY_VARIANT
#undef VARIANT

#ifdef TOKEN_DEF
    #define EMPTY_VARIANT(x, token) struct x{}; \
    std::ostream& operator<<(std::ostream& os, const x& _) {\
        return os << #x << " " << token << " " << "null";\
    }

    #define VARIANT(x, type) struct x { std::string raw; type value; }; \
    std::ostream& operator<<(std::ostream& os, const x& _) {\
        return os << #x << " " << _.raw << " " << _.value;\
    }
#else
    #ifdef TOKEN_NAME
        #define EMPTY_VARIANT(x, token) x,
        #define VARIANT(x, type) x,
    #else
        #ifdef TOKEN_PROTO
            #define EMPTY_VARIANT(x, token) struct x{}; \
            std::ostream& operator<<(std::ostream& os, const x& _);
            #define VARIANT(x, type) struct x { std::string raw; type value; }; \
            std::ostream& operator<<(std::ostream& os, const x& _);
        #else 
            #define EMPTY_VARIANT(x, token) 
            #define VARIANT(x, type) 
        #endif
    #endif
#endif


EMPTY_VARIANT(LEFT_PAREN, '(')
EMPTY_VARIANT(RIGHT_PAREN, ')')
EMPTY_VARIANT(LEFT_BRACE, '{')
EMPTY_VARIANT(RIGHT_BRACE, '}')
EMPTY_VARIANT(DOT, '.')
EMPTY_VARIANT(COMMA, ',')
EMPTY_VARIANT(STAR, '*')
EMPTY_VARIANT(PLUS, '+')
EMPTY_VARIANT(MINUS, '-')
EMPTY_VARIANT(SLASH, '/')
EMPTY_VARIANT(SEMICOLON, ';')
EMPTY_VARIANT(EQUAL, '=')
EMPTY_VARIANT(EQUAL_EQUAL, "==")
EMPTY_VARIANT(BANG, '!')
EMPTY_VARIANT(BANG_EQUAL, "!=")
EMPTY_VARIANT(LESS, '<')
EMPTY_VARIANT(LESS_EQUAL, "<=")
EMPTY_VARIANT(GREATER, '>')
EMPTY_VARIANT(GREATER_EQUAL, ">=")
VARIANT(STRING, std::string)

