#include "base.h"
#include "string.h"
#include "lexer.h"

#include "string.c"
#include "lexer.c"

////////////////////////////////////////////////////
// Tests

void lexer_print_token(Lexer_Token token) {
  printf(
      "Token = Type: %-30s, Source: "STR_FMT"\n",
      lexer_token_type_str[token.type].str,
      STR_ARG(token.source)
  );
}

void lexer_print_every_token(Lexer_State *lexer) {
  Lexer_Token token = {0};
  while(token.type != Lexer_TokenType_EndOfFile) {
    token = lexer_next_token(lexer);
    lexer_print_token(token);
  }
}

#define assert_lexer_next_token(lexer, in_type) \
  assert(lexer_next_token(lexer).type == (in_type) && #in_type)

s32 main() {
  Lexer_State lexer0  = {0};
  String      source0 = S("Struct.Member = { Function() };");
  lexer_state_init(&lexer0, source0);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_Ident);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_Dot);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_Ident);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_Equal);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_BraceOpen);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_Ident);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_ParrenOpen);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_ParrenClose);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_BraceClose);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_Semicolon);
  assert_lexer_next_token(&lexer0, Lexer_TokenType_EndOfFile);

  Lexer_State lexer1  = {0};
  String      source1 = S("Value = 50");
  lexer_state_init(&lexer1, source1);
  assert_lexer_next_token(&lexer1, Lexer_TokenType_Ident);
  assert_lexer_next_token(&lexer1, Lexer_TokenType_Equal);
  assert_lexer_next_token(&lexer1, Lexer_TokenType_Error);

  Lexer_State lexer2  = {0};
  String      source2 = S("Struct.Member = { Function() };");
  lexer_state_init(&lexer2, source2);
  lexer_print_every_token(&lexer2);

  return 0;
}
