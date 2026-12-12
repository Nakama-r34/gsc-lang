#include "common.h"
#include "string.h"
#include "lexer.h"

#include "string.c"
#include "lexer.c"
#include "parser.c"

////////////////////////////////////////////////////
// Tests

void print_token(Token token) {
    printf(
        "Token = Type: %-15s, Len: %ld, Source: "STR_FMT"\n",
        token_type_names[token.type].ptr,
        token.value.len,
        STR_ARG(token.value)
    );
}

void print_every_token(Lexer *lexer) {
    Token token = {0};
    while (token.type != TK_EOF) {
        token = lexer_next_token(lexer);
        print_token(token);
    }
}

void print_ast_n(AstNode *node, uint32 depth) {
    if(!node) return;
    if(node->type != AST_LIST) {
        printf("%.*s", depth * 2, "                        ");
    }
    switch(node->type) {
        case AST_LIST: {
            AstNode* item = NULL;
            sll_for_each(node->next, item) { print_ast_n(item, depth); } 
        } break;
        case AST_IF: {
            printf("AstNode("STR_FMT")\n", STR_ARG(node->name)); 
            print_ast_n(node->u.if_expr.cond_expr, depth + 1);
            print_ast_n(node->u.if_expr.then_expr, depth + 1);
            print_ast_n(node->u.if_expr.else_expr, depth + 1);
        } break;
        case AST_WHILE: {
            printf("AstNode("STR_FMT")\n", STR_ARG(node->name)); 
            print_ast_n(node->u.while_expr.cond_expr, depth + 1);
            print_ast_n(node->u.while_expr.loop_expr, depth + 1);
        } break;
        case AST_FUNC: {
            printf("AstNode("STR_FMT")\n", STR_ARG(node->name)); 
            print_ast_n(node->u.func_expr.type_list, depth + 1);
            print_ast_n(node->u.func_expr.name_list, depth + 1);
            print_ast_n(node->u.func_expr.return_expr, depth + 1);
            print_ast_n(node->u.func_expr.body_expr, depth + 1);
        } break;
        case AST_DECL: {
            printf("AstNode("STR_FMT")\n", STR_ARG(node->name)); 
            print_ast_n(node->u.decl_expr.type_expr, depth + 1);
            print_ast_n(node->u.decl_expr.name_expr, depth + 1);
            print_ast_n(node->u.decl_expr.body_expr, depth + 1);
        } break;
        case AST_BLOCK: {
            printf("AstNode("STR_FMT")\n", STR_ARG(node->name)); 
            print_ast_n(node->u.block_expr.body_list, depth + 1);
        } break;
        case AST_MATCH: {
            printf("AstNode("STR_FMT")\n", STR_ARG(node->name)); 
            print_ast_n(node->u.match_expr.cond_expr, depth + 1);
            print_ast_n(node->u.match_expr.case_list, depth + 1);
        } break;
        case AST_CASE: {
            printf("AstNode("STR_FMT")\n", STR_ARG(node->name)); 
            print_ast_n(node->u.case_expr.type_expr, depth + 1);
            print_ast_n(node->u.case_expr.name_expr, depth + 1);
            print_ast_n(node->u.case_expr.body_expr, depth + 1);
        } break;
        case AST_MODULE: {
            printf("AstNode("STR_FMT")\n", STR_ARG(node->name)); 
            print_ast_n(node->u.module_expr.decl_list, depth + 1);
        } break;
        case AST_IDENT: {
            printf("AstNode(Name: "STR_FMT")\n", STR_ARG(node->name)); 
        } break;
        case AST_LIT: {
            printf("AstNode(Name: "STR_FMT")\n", STR_ARG(node->name)); 
        } break;
        default: break;
    }
}

void print_ast(AstNode *node) {
    print_ast_n(node, 0);
    printf("\n");
}

void test_next_token_ex(
        Lexer *lexer,
        TokenType type,
        String name,
        int32 line,
        const char *func
) {
    Token token = lexer_next_token(lexer);

    if(token.type != type) {
        printf("FAILED %-10s:%d: Got: "STR_FMT", Expected: "STR_FMT"\n",
                func, line,
                STR_ARG(token_type_names[token.type]),
                STR_ARG(token_type_names[type])
        );
        return;
    }

    switch(token.type) {
        case TK_IDENT:
        case TK_NUMBER: {
            if(!str_eq(token.value, name)) {
                printf("FAILED %-10s:%d: str_eq("STR_FMT""STR_FMT")\n",
                        func, line,
                        STR_ARG(token.value),
                        STR_ARG(name)
                );
            }
        } break;
        default: break;
    }
}

#define test_next_token(lexer, type, name) \
    test_next_token_ex((lexer), (type), (name), __LINE__, __func__)

void test_decl(Arena *arena, bool print) {
    Lexer  lexer  = {0};
    Parser parser = {0};
    (void)parser;

    Source source = { .data = S("Type name = 69") };
    lexer_init(&lexer, &source);
    test_next_token(&lexer, TK_IDENT    , S("Type"));
    test_next_token(&lexer, TK_IDENT    , S("name"));
    test_next_token(&lexer, TK_EQ       , S(""));
    test_next_token(&lexer, TK_NUMBER   , S("69"));
    test_next_token(&lexer, TK_EOF      , S(""));

    if(print) {
        lexer_init(&lexer, &source);
        print_every_token(&lexer);
    }

    lexer_init(&lexer, &source);
    parser_init(&parser, arena, &lexer);
    AstNode *ast = parser_run(&parser);

    if(print) {
        print_ast(ast);
    }
}

void test_func(Arena *arena, bool print) {
    Lexer  lexer  = {0};
    Parser parser = {0};
    (void)parser;

    Source source = { .data = S("func Int(Int a) body") };
    lexer_init(&lexer, &source);
    test_next_token(&lexer, TK_IDENT    , S("func"));
    test_next_token(&lexer, TK_IDENT    , S("Int"));
    test_next_token(&lexer, TK_LPAREN   , S(""));
    test_next_token(&lexer, TK_IDENT    , S("Int"));
    test_next_token(&lexer, TK_IDENT    , S("a"));
    test_next_token(&lexer, TK_RPAREN   , S(""));
    test_next_token(&lexer, TK_IDENT    , S("body"));
    test_next_token(&lexer, TK_EOF      , S(""));

    if(print) {
        lexer_init(&lexer, &source);
        print_every_token(&lexer);
    }

    lexer_init(&lexer, &source);
    parser_init(&parser, arena, &lexer);
    AstNode *ast = parser_run(&parser);

    if(print) {
        print_ast(ast);
    }
}

void test_while(Arena *arena, bool print) {
    Lexer  lexer  = {0};
    Parser parser = {0};
    (void)parser;

    Source source = { .data = S("while cond body") };
    lexer_init(&lexer, &source);
    test_next_token(&lexer, TK_IDENT    , S("while"));
    test_next_token(&lexer, TK_IDENT    , S("cond"));
    test_next_token(&lexer, TK_IDENT    , S("body"));
    test_next_token(&lexer, TK_EOF      , S(""));

    if(print) {
        lexer_init(&lexer, &source);
        print_every_token(&lexer);
    }

    lexer_init(&lexer, &source);
    parser_init(&parser, arena, &lexer);
    AstNode *ast = parser_run(&parser);

    if(print) {
        print_ast(ast);
    }
}

void test_if(Arena *arena, bool print) {
    Lexer  lexer  = {0};
    Parser parser = {0};
    (void)parser;

    Source source = { .data = S("if cond body else body") };
    lexer_init(&lexer, &source);
    test_next_token(&lexer, TK_IDENT    , S("if"));
    test_next_token(&lexer, TK_IDENT    , S("cond"));
    test_next_token(&lexer, TK_IDENT    , S("body"));
    test_next_token(&lexer, TK_IDENT    , S("else"));
    test_next_token(&lexer, TK_IDENT    , S("body"));
    test_next_token(&lexer, TK_EOF      , S(""));

    if(print) {
        lexer_init(&lexer, &source);
        print_every_token(&lexer);
    }

    lexer_init(&lexer, &source);
    parser_init(&parser, arena, &lexer);
    AstNode *ast = parser_run(&parser);

    if(print) {
        print_ast(ast);
    }
}

void test_block(Arena *arena, bool print) {
    Lexer  lexer  = {0};
    Parser parser = {0};
    (void)parser;

    Source source = { .data = S("{ expr1; expr2; }") };
    lexer_init(&lexer, &source);
    test_next_token(&lexer, TK_LBRACE   , S(""));
    test_next_token(&lexer, TK_IDENT    , S("expr1"));
    test_next_token(&lexer, TK_SEMICOLON, S(""));
    test_next_token(&lexer, TK_IDENT    , S("expr2"));
    test_next_token(&lexer, TK_SEMICOLON, S(""));
    test_next_token(&lexer, TK_RBRACE   , S(""));
    test_next_token(&lexer, TK_EOF      , S(""));

    if(print) {
        lexer_init(&lexer, &source);
        print_every_token(&lexer);
    }

    lexer_init(&lexer, &source);
    parser_init(&parser, arena, &lexer);
    AstNode *ast = parser_run(&parser);

    if(print) {
        print_ast(ast);
    }
}

void test_module(Arena *arena, bool print) {
    Lexer  lexer  = {0};
    Parser parser = {0};
    (void)parser;

    Source source = { .data = S(""
        "Int add = func Int(Int a Int b) {  "
        "    Bool error = 0;                "
        "    if a {                         "
        "        Int a = a;                 "
        "    } else if b {                  "
        "        Int b = b;                 "
        "    } else {                       "
        "        Bool error = 1;            "
        "    }                              "
        "}                                  "
        "                                   "
        "Iter iter = func Bool(Cond cond) { "
        "    while cond {                   "
        "        {weird type} val = 3;      "
        "    }                              "
        "}                                  "
    )};
    lexer_init(&lexer, &source);
    // pls no T-T
    test_next_token(&lexer, TK_IDENT    , S("Int"));

    if(print) {
        lexer_init(&lexer, &source);
        print_every_token(&lexer);
    }

    lexer_init(&lexer, &source);
    parser_init(&parser, arena, &lexer);
    AstNode *ast = parser_run(&parser);

    if(print) {
        print_ast(ast);
    }
}

void test_any(Arena *arena, bool print) {
    Lexer  lexer  = {0};
    Parser parser = {0};
    (void)parser;

    Source source = { .data = S(""
        "{ Int; None; } a = 50;     "
        "match a {                  "
        "    Int i = {              "
        "        Int b = i;         "
        "    }                      "
        "    None = {               "
        "        Error error = 1;   "
        "    }                      "
        "}                          "
    )};

    if(print) {
        lexer_init(&lexer, &source);
        print_every_token(&lexer);
    }

    lexer_init(&lexer, &source);
    parser_init(&parser, arena, &lexer);
    AstNode *ast = parser_run(&parser);

    if(print) {
        print_ast(ast);
    }
}

int32 main() {
    bool print = true;
    Arena *arena = arena_create();

    test_any(arena, print);

    test_decl(arena, !print);
    test_func(arena, !print);
    test_while(arena, !print);
    test_if(arena, !print);
    test_block(arena, !print);
    test_module(arena, !print);

    arena_destroy(arena);

    return 0;
}
