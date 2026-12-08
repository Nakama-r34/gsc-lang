////////////////////////////////////////////////////
// String

bool is_upper(uint8 c) {
    return 'A' <= c && c <= 'Z';
}

bool is_lower(uint8 c) {
    return 'a' <= c && c <= 'z';
}

bool char_is_alpha(uint8 c) {
    return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z');
}

bool char_is_num(uint8 c) {
    return ('1' <= c && c <= '9');
}

bool char_is_whitespace(uint8 c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

