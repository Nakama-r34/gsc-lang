#ifndef LEXER_H
#define LEXER_H

////////////////////////////////////////////////////
// Lexer

typedef struct Lexer {
    uint8 *start;
    uint8 *current;
    uint8 *end;
} Lexer;

#define X_TOKENS    \
    X(TK_NONE)      \
    X(TK_IDENT)     \
    X(TK_LPAREN)    \
    X(TK_RPAREN)    \
    X(TK_LBRACE)    \
    X(TK_RBRACE)    \
    X(TK_SEMICOLON) \
    X(TK_EQ)        \
    X(TK_DOT)       \
    X(TK_EOF)       \
    X(TK_ERR)       \
    X(TK_MAX)       \

#define X(NAME) NAME,
typedef enum {
    X_TOKENS
} TokenType;
#undef X

#define X(NAME) S(#NAME),
String token_type_names[TK_MAX + 1] = {
    X_TOKENS
};
#undef X

typedef struct Token {
    String source;
    TokenType type;
} Token;

void lexer_init(Lexer *lexer, String source);

Token lexer_next_token(Lexer *lexer);

#endif // LEXER_H
