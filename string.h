#ifndef STRING_H
#define STRING_H

////////////////////////////////////////////////////
// String

typedef struct String {
    uint8   *str;
    uint64  size;
} String;

#define STR_FMT "%.*s"
#define STR_ARG(expr) (int)(expr).size, (expr).str

#define S(expr) (String){ .str = (uint8 *)(expr), .size = __builtin_strlen(expr) }

bool is_upper(uint8 c);
bool is_lower(uint8 c);

bool char_is_alpha(uint8 c);
bool char_is_num(uint8 c);
bool char_is_whitespace(uint8 c);

#endif // STRING_H
