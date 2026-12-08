////////////////////////////////////////////////////
// String

String str_from_cstr(char *cstr) {
  size_t size = strlen(cstr);
  return (String) { .str = (u8 *)cstr, .size = size };
}

b8 is_upper(u8 c) {
  return 'A' <= c && c <= 'Z';
}

b8 is_lower(u8 c) {
  return 'a' <= c && c <= 'z';
}

b8 char_is_alpha(u8 c) {
  return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z');
}

b8 char_is_num(u8 c) {
  return ('1' <= c && c <= '9');
}

b8 char_is_whitespace(u8 c) {
  return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

