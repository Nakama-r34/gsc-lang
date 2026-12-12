#include "parser.h"
#include "list.h"
#include "common.h"
#include "arena.h"


private Token view_token(Parser *parser, uint32 n) {
    assert(n < 3 && "view_token");
    return parser->next[n];
}

private Token next_token(Parser *parser) {
    parser->next[0] = parser->next[1];
    parser->next[1] = parser->next[2];
    parser->next[2] = lexer_next_token(parser->lexer);
    return parser->next[0];
}

private void assert_token(Token token, TokenType type) {
    assert(token.type == type);
}

// Needs to use Arena, cant free rn
private AstNode *alloc_ast_node(Parser *parser) {
    AstNode *node = arena_calloc(parser->arena, sizeof(AstNode));
    assert(node && "Buy memory!");
    return node;
}

private AstNode *parse_expr(Parser *parser);

/////////////////////////////////////
// Prefix Expr

// ident
private AstNode *parse_ident(Parser *parser) {
    AstNode *expr = alloc_ast_node(parser);

    Token token = next_token(parser);
    assert_token(token, TK_IDENT);

    expr->type = AST_IDENT;
    expr->name = token.value;
    return expr;
}

// lit
private AstNode *parse_number(Parser *parser) {
    AstNode *expr = alloc_ast_node(parser);

    Token token = next_token(parser);
    assert_token(token, TK_NUMBER);

    expr->type = AST_LIT;
    expr->name = token.value;
    return expr;
}

// "if" expr expr ("else" expr)?
private AstNode *parse_if(Parser *parser) {
    AstNode *expr = alloc_ast_node(parser);

    Token token = next_token(parser);
    assert_token(token, TK_IDENT);

    Token name = token;
    AstNode *cond_expr = parse_expr(parser);
    AstNode *then_expr = parse_expr(parser);

    token = view_token(parser, 1);
    AstNode *else_expr = NULL;
    if(str_eq(token.value, S("else"))) {
        token = next_token(parser);
        else_expr = parse_expr(parser);
    }

    expr->type = AST_IF;
    expr->name = name.value;
    expr->u.if_expr.cond_expr = cond_expr;
    expr->u.if_expr.then_expr = then_expr;
    expr->u.if_expr.else_expr = else_expr;
    return expr;
}

// "while" expr expr
private AstNode *parse_while(Parser *parser) {
    AstNode *expr = alloc_ast_node(parser);

    Token token = next_token(parser);
    assert_token(token, TK_IDENT);

    Token name = token;
    AstNode *cond_expr = parse_expr(parser);
    AstNode *loop_expr = parse_expr(parser);

    expr->type = AST_WHILE;
    expr->name = name.value;
    expr->u.while_expr.cond_expr = cond_expr;
    expr->u.while_expr.loop_expr = loop_expr;
    return expr;
}

// "func" expr "(" (expr ident)?* ")" expr
private AstNode *parse_func(Parser *parser) {
    AstNode *expr = alloc_ast_node(parser);

    Token token = next_token(parser);
    assert_token(token, TK_IDENT);

    Token name = token;
    AstNode *return_expr = parse_expr(parser);

    token = next_token(parser);
    assert_token(token, TK_LPAREN);

    AstNode *type_head = alloc_ast_node(parser);
    AstNode *name_head = alloc_ast_node(parser);
    AstNode *type_tail = NULL;
    AstNode *name_tail = NULL;
    type_head->type = AST_LIST;
    name_head->type = AST_LIST;

    while(token.type != TK_RPAREN) {
        if(token.type == TK_EOF) break;
        AstNode *type_expr = parse_expr(parser);
        AstNode *name_expr = parse_ident(parser);
        sll_queue_push(type_head->next, type_tail, type_expr);
        sll_queue_push(name_head->next, name_tail, name_expr);
        token = view_token(parser, 1);
    }
    token = next_token(parser);
    assert_token(token, TK_RPAREN);

    AstNode *body_expr = parse_expr(parser);

    expr->type = AST_FUNC;
    expr->name = name.value;
    expr->u.func_expr.type_list = type_head;
    expr->u.func_expr.name_list = name_head;
    expr->u.func_expr.body_expr = body_expr;
    expr->u.func_expr.return_expr = return_expr;
    return expr;
}

// "{" (expr (";")? )?* "}"
private AstNode *parse_block(Parser *parser) {
    AstNode *expr = alloc_ast_node(parser);

    Token token = next_token(parser);
    assert_token(token, TK_LBRACE);

    AstNode *body_head = alloc_ast_node(parser);
    AstNode *body_tail = NULL;
    body_head->type = AST_LIST;

    while(token.type != TK_RBRACE) {
        if(token.type == TK_EOF) break;
        AstNode *body_expr = parse_expr(parser);
        sll_queue_push(body_head->next, body_tail, body_expr);
        token = view_token(parser, 1);

        if(token.type == TK_SEMICOLON) {
            token = next_token(parser);
            token = view_token(parser, 1);
        }
    }
    token = next_token(parser);
    assert_token(token, TK_RBRACE);

    expr->type = AST_BLOCK;
    expr->name = S("block");
    expr->u.block_expr.body_list = body_head;
    return expr;
}

// expr (ident)? "=" expr
private AstNode *parse_case(Parser *parser) {
    AstNode *expr = alloc_ast_node(parser);

    AstNode *type_expr = parse_expr(parser);

    Token token = next_token(parser);
    AstNode *name_expr = NULL;
    if(token.type == TK_IDENT) {
        name_expr = parse_ident(parser);
    }

    token = next_token(parser);
    assert_token(token, TK_EQ);

    AstNode *body_expr = parse_expr(parser);

    expr->type = AST_CASE;
    expr->name = S("case");
    expr->u.case_expr.type_expr = type_expr; // can also be typical expr
    expr->u.case_expr.name_expr = name_expr;
    expr->u.case_expr.body_expr = body_expr;
    return expr;
}

// "match" expr "{" case?* "}"
private AstNode *parse_match(Parser *parser) {
    AstNode *expr = alloc_ast_node(parser);

    Token token = next_token(parser);
    assert_token(token, TK_IDENT);

    Token name = token;
    AstNode *cond_expr = parse_expr(parser);

    token = next_token(parser);
    assert_token(token, TK_LBRACE);

    AstNode *case_head = alloc_ast_node(parser);
    AstNode *case_tail = NULL;
    case_head->type = AST_LIST;

    while(token.type != TK_RBRACE) {
        if(token.type == TK_EOF) break;
        AstNode *case_expr = parse_case(parser);
        sll_queue_push(case_head->next, case_tail, case_expr);
        token = view_token(parser, 1);
    }
    token = next_token(parser);
    assert_token(token, TK_RBRACE);

    expr->type = AST_MATCH;
    expr->name = name.value;
    expr->u.match_expr.cond_expr = cond_expr;
    expr->u.match_expr.case_list = case_head;
    return expr;
}

private AstNode *parse_prefix(Parser *parser) {
    Token token = view_token(parser, 1);
    AstNode *expr = NULL;
    switch(token.type) {
        case TK_IDENT: {
            String name = token.value;
            if(str_eq(name, S("if")))         expr = parse_if(parser);
            else if(str_eq(name, S("while"))) expr = parse_while(parser);
            else if(str_eq(name, S("func")))  expr = parse_func(parser);
            else if(str_eq(name, S("match"))) expr = parse_match(parser);
            else                              expr = parse_ident(parser);
        } break;
        case TK_LBRACE: expr = parse_block(parser);  break;
        case TK_NUMBER: expr = parse_number(parser); break;
        default: {
        } break;
    }
    return expr;
}

/////////////////////////////////////
// Infix Expr

private AstNode *parse_infix(Parser *parser, AstNode *left) {
    (void)parser;
    return left;
}

/////////////////////////////////////
// Postfix Expr

// expr ident "=" expr
private AstNode *parse_decl(Parser *parser, AstNode *left) {
    AstNode *expr = alloc_ast_node(parser);

    AstNode *type_expr = left;
    AstNode *name_expr = parse_ident(parser);

    Token token = next_token(parser);
    assert_token(token, TK_EQ);

    AstNode *body_expr = parse_expr(parser);

    expr->type = AST_DECL;
    expr->name = S("decl");
    expr->u.decl_expr.type_expr = type_expr;
    expr->u.decl_expr.name_expr = name_expr;
    expr->u.decl_expr.body_expr = body_expr;
    return expr;
}

private AstNode *parse_postfix(Parser *parser, AstNode *left) {
    Token token = view_token(parser, 1);
    switch(token.type) {
        case TK_IDENT: {
            TokenType type = view_token(parser, 2).type;
            if(type == TK_EQ) left = parse_decl(parser, left);
        } break;
        case TK_LPAREN: {
        } break;
        default: {
        } break;
    }
    return left;
}

private AstNode *parse_expr(Parser *parser) {
    AstNode *left = NULL;

    left = parse_prefix(parser);
    left = parse_postfix(parser, left);

    while(false) {
        left = parse_infix(parser, left);
        left = parse_postfix(parser, left);
    }

    return left;
}

void parser_init(Parser *parser, Arena *arena, Lexer *lexer) {
    parser->lexer = lexer;
    parser->arena = arena;
    parser->next[1] = lexer_next_token(parser->lexer);
    parser->next[2] = lexer_next_token(parser->lexer);
}

// NOTE: every call to expr will leave at its last token
// Example: TK_IDENT TK_EQ TK_NUMBER
// Before the 1st call to parse_expr the current token is TK_NONE
// After  the 1st call to parse_expr the current token is TK_IDENT
// After  the 2nd call to parse_expr the current token is TK_EQ
// After  the 3rd call to parse_expr the current token is TK_NUMBER

AstNode *parser_run(Parser *parser) {
    Token token = {0};
    AstNode *module = alloc_ast_node(parser);

    AstNode *decl_head = alloc_ast_node(parser);
    AstNode *decl_tail = NULL;
    decl_head->type = AST_LIST;

    while(token.type != TK_EOF) {
        AstNode *decl_expr = parse_expr(parser);
        if(!decl_expr) break;
        sll_queue_push(decl_head->next, decl_tail, decl_expr);
        token = view_token(parser, 1);

        if(token.type == TK_SEMICOLON) {
            token = next_token(parser);
            token = view_token(parser, 1);
        }
    }

    module->type = AST_MODULE;
    module->name = S("module");
    module->u.module_expr.decl_list = decl_head;

    return module;
}
