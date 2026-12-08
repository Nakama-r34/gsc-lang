////////////////////////////////////////////////////
// Lexer - Helper

private bool state_is_zero(Lexer *lexer) {
    if (lexer->start)    return false;
    if (lexer->current)  return false;
    if (lexer->end)      return false;
    return true;
}

private void state_advance_current(Lexer *lexer) {
    if (lexer->current >= lexer->end) return;
    lexer->current++;
}

private void state_advance_start(Lexer *lexer) {
    lexer->start = lexer->current;
}

private uint8 state_view_current(Lexer *lexer) {
    if (lexer->current >= lexer->end) return 0;
    return *lexer->current;
}

private inline bool char_is_ident(uint8 c) {
    return char_is_alpha(c) || c == '_';
}

private void lex_ident(Lexer *lexer) {
    uint8 c = state_view_current(lexer);
    while (char_is_ident(c) || char_is_num(c)) {
        state_advance_current(lexer);
        c = state_view_current(lexer);
    }
}

private void lex_whitespace(Lexer *lexer) {
    uint8 c = state_view_current(lexer);
    while (char_is_whitespace(c)) {
        state_advance_current(lexer);
        c = state_view_current(lexer);
    }
    state_advance_start(lexer);
}

private inline Token make_token(Lexer *lexer, TokenType type) {
    return (Token) {
        .type = type,
        .source = {
            .str  = lexer->start,
            .size = lexer->current - lexer->start,
        }
    };
}

////////////////////////////////////////////////////
// Lexer - External

void lexer_init(Lexer *lexer, String source) {
    lexer->start = source.str;
    lexer->current = lexer->start;
    lexer->end = source.str + source.size;
}

Token lexer_next_token(Lexer *lexer) {
    if (state_is_zero(lexer)) assert(!"call lexer_init first");

    Token result = {0};
    state_advance_start(lexer);
    lex_whitespace(lexer);

    uint8 c = state_view_current(lexer);
    state_advance_current(lexer);

    switch (c) {
        case   0: result = make_token(lexer, TK_EOF);       break;
        case '(': result = make_token(lexer, TK_LPAREN);    break;
        case ')': result = make_token(lexer, TK_RPAREN);    break;
        case '{': result = make_token(lexer, TK_LBRACE);    break;
        case '}': result = make_token(lexer, TK_RBRACE);    break;
        case ';': result = make_token(lexer, TK_SEMICOLON); break;
        case '=': result = make_token(lexer, TK_EQ);        break;
        case '.': result = make_token(lexer, TK_DOT);       break;
        
        default: {
            if (char_is_ident(c)) {
                lex_ident(lexer);
                result = make_token(lexer, TK_IDENT);
            } else {
                result = make_token(lexer, TK_ERR);
            }

            break;
        }
    }

    return result;
}
