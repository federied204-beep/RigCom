#include "../../include/rigcom.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== PARSER STATE ===== */
typedef struct {
    AstNode **nodes;
    uint32_t count;
    uint32_t capacity;
} AstBuilder;

static AstBuilder builder = {0};

/* ===== AST NODE CREATION ===== */
static AstNode* ast_create_node(AstNodeType type, uint32_t line, uint32_t col) {
    if (builder.count >= builder.capacity) {
        builder.capacity = builder.capacity == 0 ? 256 : builder.capacity * 2;
        builder.nodes = realloc(builder.nodes, sizeof(AstNode*) * builder.capacity);
    }
    
    AstNode *node = malloc(sizeof(AstNode));
    node->type = type;
    node->line = line;
    node->col = col;
    node->expr_type.kind = TYPE_UNKNOWN;
    
    builder.nodes[builder.count++] = node;
    return node;
}

/* ===== PARSER: EXPRESSION ===== */
static AstNode* parse_expression(const char *source, uint32_t *pos);

static AstNode* parse_primary(const char *source, uint32_t *pos) {
    while (*pos < strlen(source) && isspace(source[*pos])) (*pos)++;
    
    if (*pos >= strlen(source)) return NULL;
    
    char c = source[*pos];
    
    /* Integer literal */
    if (isdigit(c)) {
        AstNode *node = ast_create_node(AST_INT_LITERAL, 0, *pos);
        char num_str[64] = {0};
        int i = 0;
        while (*pos < strlen(source) && isdigit(source[*pos])) {
            num_str[i++] = source[(*pos)++];
        }
        node->data.int_literal.value = atoll(num_str);
        node->expr_type.kind = TYPE_INT64;
        return node;
    }
    
    /* String literal */
    if (c == '"') {
        AstNode *node = ast_create_node(AST_STRING_LITERAL, 0, *pos);
        (*pos)++; /* skip opening quote */
        char str[512] = {0};
        int i = 0;
        while (*pos < strlen(source) && source[*pos] != '"') {
            str[i++] = source[(*pos)++];
        }
        if (*pos < strlen(source)) (*pos)++; /* skip closing quote */
        node->data.string_literal.value = malloc(i + 1);
        strcpy(node->data.string_literal.value, str);
        node->expr_type.kind = TYPE_POINTER;
        return node;
    }
    
    /* Identifier or function call */
    if (isalpha(c) || c == '_') {
        char ident[256] = {0};
        int i = 0;
        while (*pos < strlen(source) && (isalnum(source[*pos]) || source[*pos] == '_')) {
            ident[i++] = source[(*pos)++];
        }
        
        while (*pos < strlen(source) && isspace(source[*pos])) (*pos)++;
        
        /* Check for function call */
        if (*pos < strlen(source) && source[*pos] == '(') {
            AstNode *node = ast_create_node(AST_CALL, 0, *pos);
            node->data.call.name = malloc(strlen(ident) + 1);
            strcpy(node->data.call.name, ident);
            node->data.call.args = NULL;
            node->data.call.arg_count = 0;
            (*pos)++; /* skip '(' */
            
            /* Parse arguments (simplified) */
            while (*pos < strlen(source) && source[*pos] != ')') {
                if (source[*pos] == ',') (*pos)++;
                while (*pos < strlen(source) && isspace(source[*pos])) (*pos)++;
            }
            if (*pos < strlen(source)) (*pos)++; /* skip ')' */
            return node;
        }
        
        /* Simple identifier */
        AstNode *node = ast_create_node(AST_IDENTIFIER, 0, *pos - i);
        node->data.identifier.name = malloc(strlen(ident) + 1);
        strcpy(node->data.identifier.name, ident);
        return node;
    }
    
    /* Parenthesized expression */
    if (c == '(') {
        (*pos)++;
        AstNode *expr = parse_expression(source, pos);
        while (*pos < strlen(source) && source[*pos] != ')') (*pos)++;
        if (*pos < strlen(source)) (*pos)++;
        return expr;
    }
    
    return NULL;
}

/* ===== PARSER: BINARY OPERATIONS ===== */
static AstNode* parse_expression(const char *source, uint32_t *pos) {
    AstNode *left = parse_primary(source, pos);
    
    while (*pos < strlen(source)) {
        while (*pos < strlen(source) && isspace(source[*pos])) (*pos)++;
        
        if (*pos >= strlen(source)) break;
        
        char c = source[*pos];
        if (!strchr("+-*/%&|^<>=", c)) break;
        
        AstNode *node = ast_create_node(AST_BINOP, 0, *pos);
        char op[4] = {0};
        int op_len = 0;
        while (*pos < strlen(source) && strchr("+-*/%&|^<>=", source[*pos])) {
            op[op_len++] = source[(*pos)++];
        }
        node->data.binop.op = malloc(op_len + 1);
        strcpy(node->data.binop.op, op);
        node->data.binop.left = left;
        node->data.binop.right = parse_primary(source, pos);
        left = node;
    }
    
    return left;
}

/* ===== PARSER: STATEMENT ===== */
static AstNode* parse_statement(const char *source, uint32_t *pos) {
    while (*pos < strlen(source) && isspace(source[*pos])) (*pos)++;
    
    if (*pos >= strlen(source)) return NULL;
    
    /* Variable declaration */
    if (strncmp(&source[*pos], "int", 3) == 0 ||
        strncmp(&source[*pos], "float", 5) == 0 ||
        strncmp(&source[*pos], "char", 4) == 0) {
        
        AstNode *node = ast_create_node(AST_VARDEF, 0, *pos);
        
        /* Skip type keyword */
        while (*pos < strlen(source) && !isspace(source[*pos])) (*pos)++;
        while (*pos < strlen(source) && isspace(source[*pos])) (*pos)++;
        
        /* Get variable name */
        char name[256] = {0};
        int i = 0;
        while (*pos < strlen(source) && (isalnum(source[*pos]) || source[*pos] == '_')) {
            name[i++] = source[(*pos)++];
        }
        node->data.vardef.name = malloc(strlen(name) + 1);
        strcpy(node->data.vardef.name, name);
        
        /* Check for initialization */
        while (*pos < strlen(source) && isspace(source[*pos])) (*pos)++;
        if (*pos < strlen(source) && source[*pos] == '=') {
            (*pos)++;
            node->data.vardef.init = parse_expression(source, pos);
        }
        
        return node;
    }
    
    /* Assignment */
    AstNode *expr = parse_expression(source, pos);
    if (expr && *pos < strlen(source) && source[*pos] == '=') {
        AstNode *node = ast_create_node(AST_ASSIGNMENT, expr->line, expr->col);
        (*pos)++;
        node->data.assignment.lhs = expr;
        node->data.assignment.rhs = parse_expression(source, pos);
        return node;
    }
    
    return expr;
}

/* ===== PARSER: FUNCTION DEFINITION ===== */
static AstNode* parse_function(const char *source, uint32_t *pos) {
    /* Skip return type */
    while (*pos < strlen(source) && !isspace(source[*pos])) (*pos)++;
    while (*pos < strlen(source) && isspace(source[*pos])) (*pos)++;
    
    /* Get function name */
    char func_name[256] = {0};
    int i = 0;
    while (*pos < strlen(source) && (isalnum(source[*pos]) || source[*pos] == '_')) {
        func_name[i++] = source[(*pos)++];
    }
    
    AstNode *node = ast_create_node(AST_FUNCDEF, 0, *pos - i);
    node->data.funcdef.name = malloc(strlen(func_name) + 1);
    strcpy(node->data.funcdef.name, func_name);
    node->data.funcdef.return_type.kind = TYPE_INT32;
    node->data.funcdef.params = NULL;
    node->data.funcdef.param_count = 0;
    
    /* Skip parameters (simplified) */
    while (*pos < strlen(source) && source[*pos] != '{') (*pos)++;
    if (*pos < strlen(source)) (*pos)++; /* skip '{' */
    
    /* Parse function body (simplified) */
    AstNode *body = ast_create_node(AST_BLOCK, 0, *pos);
    body->data.block.stmts = malloc(sizeof(AstNode*) * 64);
    body->data.block.count = 0;
    
    while (*pos < strlen(source) && source[*pos] != '}') {
        AstNode *stmt = parse_statement(source, pos);
        if (stmt && body->data.block.count < 64) {
            body->data.block.stmts[body->data.block.count++] = stmt;
        }
        while (*pos < strlen(source) && (isspace(source[*pos]) || source[*pos] == ';')) (*pos)++;
    }
    if (*pos < strlen(source)) (*pos)++; /* skip '}' */
    
    node->data.funcdef.body = body;
    return node;
}

/* ===== PARSE SINGLE FILE ===== */
AstNode* rigparse_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return NULL;
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    char *source = malloc(size + 1);
    fread(source, size, 1, f);
    source[size] = '\0';
    fclose(f);
    
    uint32_t pos = 0;
    AstNode *root = ast_create_node(AST_BLOCK, 0, 0);
    root->data.block.stmts = malloc(sizeof(AstNode*) * 256);
    root->data.block.count = 0;
    
    /* Parse all top-level functions */
    while (pos < strlen(source)) {
        while (pos < strlen(source) && isspace(source[pos])) pos++;
        if (pos >= strlen(source)) break;
        
        /* Check if it's a function definition */
        uint32_t temp_pos = pos;
        while (temp_pos < strlen(source) && !isspace(source[temp_pos])) temp_pos++;
        temp_pos += 100; /* skip to next word */
        
        AstNode *node = parse_function(source, &pos);
        if (node && root->data.block.count < 256) {
            root->data.block.stmts[root->data.block.count++] = node;
        }
    }
    
    free(source);
    return root;
}

/* ===== PARSE PROJECT ===== */
void rigparse_project(ProjectCtx *proj) {
    for (uint32_t i = 0; i < proj->source_count; i++) {
        AstNode *ast = rigparse_file(proj->source_files[i]);
        if (ast && proj->ast_count < MAX_FILES) {
            proj->ast_roots[proj->ast_count++] = ast;
        }
    }
}
