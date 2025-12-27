#undef EMPTY_VARIANT
#undef VARIANT
#undef EMPTY_VARIANT_NO_DEFAULT_OS
#undef VARIANT_NO_DEFAULT_OS

#ifdef TOKEN_DEF
    #define EMPTY_VARIANT(x, token) struct x{}; \
    std::ostream& operator<<(std::ostream& os, const x& _) {\
        return os << #x << " " << token << " " << "null";\
    }

    #define VARIANT(x, type) struct x { std::string raw; type value; }; \
    std::ostream& operator<<(std::ostream& os, const x& _) {\
        return os << #x << " " << _.raw << " " << _.value;\
    }

    #define EMPTY_VARIANT_NO_DEFAULT_OS(x) struct x  {}; \
    std::ostream& operator<<(std::ostream& os, const x& _); 

    #define VARIANT_NO_DEFAULT_OS(x, type) struct x { std::string raw; type value; }; \
    std::ostream& operator<<(std::ostream& os, const x& _); 
#else
    #ifdef TOKEN_NAME
        #define EMPTY_VARIANT(x, token) x,
        #define VARIANT(x, type) x,
        #define EMPTY_VARIANT_NO_DEFAULT_OS(x) x,
        #define VARIANT_NO_DEFAULT_OS(x, type) x, 
    #else
        #ifdef TOKEN_PROTO
            #define EMPTY_VARIANT(x, token) struct x{}; \
            std::ostream& operator<<(std::ostream& os, const x& _);
            #define VARIANT(x, type) struct x { std::string raw; type value; }; \
            std::ostream& operator<<(std::ostream& os, const x& _);

            #define EMPTY_VARIANT_NO_DEFAULT_OS(x) struct x  {}; \
            std::ostream& operator<<(std::ostream& os, const x& _); 

            #define VARIANT_NO_DEFAULT_OS(x, type) struct x { std::string raw; type value; }; \
            std::ostream& operator<<(std::ostream& os, const x& _); 
        #else 
            #define EMPTY_VARIANT(x, token) 
            #define VARIANT(x, type) 

            #define EMPTY_VARIANT_NO_DEFAULT_OS(x)
            #define VARIANT_NO_DEFAULT_OS(x, type)
        #endif
    #endif
#endif

#ifdef TOKEN_NAME
    #define TOKEN_LIST_BEGIN
    #define TOKEN_LIST_END(x) x
#else
    #define TOKEN_LIST_BEGIN
    #define TOKEN_LIST_END(x) EMPTY_VARIANT_NO_DEFAULT_OS(x)
#endif




TOKEN_LIST_BEGIN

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
    VARIANT_NO_DEFAULT_OS (NUMBER, double)
    
TOKEN_LIST_END(EOF_TOKEN)