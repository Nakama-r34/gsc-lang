#ifndef STRING_H
#define STRING_H

////////////////////////////////////////////////////
// String

typedef struct String {
  u8   *str;
  u64  size;
} String;

#define STR_FMT "%.*s"
#define STR_ARG(expr) (int)(expr).size, (expr).str

#define S(expr) (String){ .str = (u8 *)(expr), .size = sizeof(expr) - 1 }

String str_from_cstr(char *cstr);

b8 is_upper(u8 c);
b8 is_lower(u8 c);

b8 char_is_alpha(u8 c);
b8 char_is_num(u8 c);
b8 char_is_whitespace(u8 c);

#endif // STRING_H
