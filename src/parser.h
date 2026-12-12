#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "string.h"
#include "arena.h"

typedef struct Parser {
    Lexer *lexer;
    Arena *arena;
    Token next[3];
} Parser;

#define X_AST       \
    X(AST_NONE)     \
    X(AST_LIST)     \
    X(AST_IF)       \
    X(AST_WHILE)    \
    X(AST_FUNC)     \
    X(AST_CALL)     \
    X(AST_MATCH)    \
    X(AST_CASE)     \
    X(AST_DECL)     \
    X(AST_IDENT)    \
    X(AST_LIT)      \
    X(AST_BLOCK)    \
    X(AST_MODULE)   \
    X(AST_MAX)

#define X(NAME) NAME,
typedef enum AstType {
    X_AST
} AstType;
#undef X

typedef struct AstNode AstNode;
typedef struct AstNode {
    AstType  type;
    String   name;
    AstNode *next;
    union AstExpr {
        struct AstIf {
            AstNode *cond_expr;
            AstNode *then_expr;
            AstNode *else_expr;
        } if_expr;
        struct AstWhile {
            AstNode *cond_expr;
            AstNode *loop_expr;
        } while_expr;
        struct AstMatch {
            AstNode *cond_expr;
            AstNode *case_list;
        } match_expr;
        struct AstCase {
            AstNode *type_expr; // can also be typical expr
            AstNode *name_expr; // only if type_expr is a type
            AstNode *body_expr;
        } case_expr;
        struct AstFunc {
            AstNode *type_list;
            AstNode *name_list;
            AstNode *body_expr;
            AstNode *return_expr;
        } func_expr;
        struct AstCall {
            AstNode *name_expr;
            AstNode *args_list;
        } call_expr;
        struct AstDecl {
            AstNode *type_expr;
            AstNode *name_expr;
            AstNode *body_expr;
        } decl_expr;
        struct AstBlock {
            AstNode *body_list;
        } block_expr;
        struct AstModule {
            AstNode *decl_list;
        } module_expr;
    } u;
} AstNode;

void parser_init(Parser *parser, Arena *arena, Lexer *lexer);
AstNode *parser_run(Parser *parser);

#endif // PARSER_H
