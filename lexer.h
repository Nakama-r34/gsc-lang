#ifndef LEXER_H
#define LEXER_H

////////////////////////////////////////////////////
// Lexer

typedef struct Lexer_State {
  u8 *start;
  u8 *current;
  u8 *end;
} Lexer_State;

typedef enum Lexer_TokenType {
  Lexer_TokenType_NONE,
  Lexer_TokenType_Ident,
  Lexer_TokenType_ParrenOpen,
  Lexer_TokenType_ParrenClose,
  Lexer_TokenType_BraceOpen,
  Lexer_TokenType_BraceClose,
  Lexer_TokenType_Semicolon,
  Lexer_TokenType_Equal,
  Lexer_TokenType_Dot,
  Lexer_TokenType_EndOfFile,
  Lexer_TokenType_Error,
  Lexer_TokenType_MAX,
} Lexer_TokenType;

String lexer_token_type_str[Lexer_TokenType_MAX] = {
  S("Lexer_TokenType_NONE"),
  S("Lexer_TokenType_Ident"),
  S("Lexer_TokenType_ParrenOpen"),
  S("Lexer_TokenType_ParrenClose"),
  S("Lexer_TokenType_BraceOpen"),
  S("Lexer_TokenType_BraceClose"),
  S("Lexer_TokenType_Semicolon"),
  S("Lexer_TokenType_Equal"),
  S("Lexer_TokenType_Dot"),
  S("Lexer_TokenType_EndOfFile"),
  S("Lexer_TokenType_Error"),
};

typedef struct Lexer_Token {
  String source;
  Lexer_TokenType type;
} Lexer_Token;

void lexer_state_init(Lexer_State *lexer, String source);

Lexer_Token lexer_next_token(Lexer_State *lexer);

#endif // LEXER_H
