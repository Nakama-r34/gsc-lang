////////////////////////////////////////////////////
// Lexer - Helper

private
b8 state_is_zero(Lexer_State *lexer) {
  if(lexer->start)    return false;
  if(lexer->current)  return false;
  if(lexer->end)      return false;
  return true;
}

private
void state_advance_current(Lexer_State *lexer) {
  if(lexer->current >= lexer->end) return;
  lexer->current++;
}

private
void state_advance_start(Lexer_State *lexer) {
  lexer->start = lexer->current;
}

private
u8 state_view_current(Lexer_State *lexer) {
  if(lexer->current >= lexer->end) return 0;
  return *lexer->current;
}

private
b8 char_is_ident(u8 c)  { return char_is_alpha(c) || c == '_'; }

private
void lex_ident(Lexer_State *lexer) {
  u8 c = state_view_current(lexer);
  while(char_is_ident(c) || char_is_num(c)) {
    state_advance_current(lexer);
    c = state_view_current(lexer);
  }
}

private
void lex_whitespace(Lexer_State *lexer) {
  u8 c = state_view_current(lexer);
  while(char_is_whitespace(c)) {
    state_advance_current(lexer);
    c = state_view_current(lexer);
  }
  state_advance_start(lexer);
}

private
Lexer_Token make_token(Lexer_State *lexer, Lexer_TokenType type) {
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
  if(state_is_zero(lexer)) assert(0 && "call lexer_state_init first");

  Lexer_Token result = {0};
  state_advance_start(lexer);
  lex_whitespace(lexer);

  u8 c = state_view_current(lexer);
  state_advance_current(lexer);

  switch(c) {
    case  0 : result = make_token(lexer, Lexer_TokenType_EndOfFile);    break;
    case '(': result = make_token(lexer, Lexer_TokenType_ParrenOpen);   break;
    case ')': result = make_token(lexer, Lexer_TokenType_ParrenClose);  break;
    case '{': result = make_token(lexer, Lexer_TokenType_BraceOpen);    break;
    case '}': result = make_token(lexer, Lexer_TokenType_BraceClose);   break;
    case ';': result = make_token(lexer, Lexer_TokenType_Semicolon);    break;
    case '=': result = make_token(lexer, Lexer_TokenType_Equal);        break;
    case '.': result = make_token(lexer, Lexer_TokenType_Dot);          break;
    default: {
      if(char_is_ident(c)) {
        lex_ident(lexer);
        result = make_token(lexer, Lexer_TokenType_Ident);
      } else {
        result = make_token(lexer, Lexer_TokenType_Error);
      }
    } break;
  }
  return result;
}
