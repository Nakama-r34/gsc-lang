////////////////////////////////////////////////////
// Lexer - Helper

b8 lexer_state_is_zero(Lexer_State *lexer) {
  if(lexer->start)    return false;
  if(lexer->current)  return false;
  if(lexer->end)      return false;
  return true;
}

void lexer_advance_current(Lexer_State *lexer) {
  if(lexer->current >= lexer->end) return;
  lexer->current++;
}

void lexer_advance_start(Lexer_State *lexer) {
  lexer->start = lexer->current;
}

u8 lexer_view_current(Lexer_State *lexer) {
  if(lexer->current >= lexer->end) return 0;
  return *lexer->current;
}

b8 lexer_is_ident(u8 c)  { return char_is_alpha(c) || c == '_'; }

void lexer_lex_ident(Lexer_State *lexer) {
  u8 c = lexer_view_current(lexer);
  while(lexer_is_ident(c) || char_is_num(c)) {
    lexer_advance_current(lexer);
    c = lexer_view_current(lexer);
  }
}

void lexer_lex_whitespace(Lexer_State *lexer) {
  u8 c = lexer_view_current(lexer);
  while(char_is_whitespace(c)) {
    lexer_advance_current(lexer);
    c = lexer_view_current(lexer);
  }
  lexer_advance_start(lexer);
}

Lexer_Token lexer_make_token(Lexer_State *lexer, Lexer_TokenType type) {
  return (Lexer_Token) {
    .type = type,
    .source = {
      .str =  lexer->start,
      .size = lexer->current - lexer->start,
    }
  };
}

////////////////////////////////////////////////////
// Lexer - External

void lexer_state_init(Lexer_State *lexer, String source) {
  lexer->start = source.str;
  lexer->current = lexer->start;
  lexer->end = source.str + source.size;
}

Lexer_Token lexer_next_token(Lexer_State *lexer) {
  if(lexer_state_is_zero(lexer)) assert(0 && "call lexer_state_init first");

  Lexer_Token result = {0};
  lexer_advance_start(lexer);
  lexer_lex_whitespace(lexer);

  u8 c = lexer_view_current(lexer);
  lexer_advance_current(lexer);

  switch(c) {
    case  0 : result = lexer_make_token(lexer, Lexer_TokenType_EndOfFile);    break;
    case '(': result = lexer_make_token(lexer, Lexer_TokenType_ParrenOpen);   break;
    case ')': result = lexer_make_token(lexer, Lexer_TokenType_ParrenClose);  break;
    case '{': result = lexer_make_token(lexer, Lexer_TokenType_BraceOpen);    break;
    case '}': result = lexer_make_token(lexer, Lexer_TokenType_BraceClose);   break;
    case ';': result = lexer_make_token(lexer, Lexer_TokenType_Semicolon);    break;
    case '=': result = lexer_make_token(lexer, Lexer_TokenType_Equal);        break;
    case '.': result = lexer_make_token(lexer, Lexer_TokenType_Dot);          break;
    default: {
      if(lexer_is_ident(c)) {
        lexer_lex_ident(lexer);
        result = lexer_make_token(lexer, Lexer_TokenType_Ident);
      } else {
        result = lexer_make_token(lexer, Lexer_TokenType_Error);
      }
    } break;
  }
  return result;
}
