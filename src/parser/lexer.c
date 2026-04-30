#include "../../include/rigcom.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ===== LEXER STATE ===== */
typedef struct {
    const char *source;
    uint32_t pos;
    uint32_t line;
    uint32_t col;
} Lexer;

static Lexer lexer_state = {0};

/* ===== TOKEN DEFINITIONS ===== */
typedef enum {
    TOK_EOF,
    TOK_INT,
    TOK_FLOAT,
    TOK_STRING,
    TOK_IDENT,
    TOK_KEYWORD,
    TOK_OP,
    TOK_PUNCT,
    TOK_NEWLINE,
    TOK_ERROR
} TokenKind;

typedef struct {
    TokenKind kind;
    char value[256];
    uint32_t line;
    uint32_t col;
} Token;

/* ===== KEYWORD TABLE ===== */
static const char *KEYWORDS[] = {
    "int", "float", "double", "char", "void", "bool",
    "if", "else", "while", "for", "return", "break", "continue",
    "struct", "union", "enum", "typedef", "static", "extern",
    "const", "volatile", "sizeof", "auto", "register"
};
#define NUM_KEYWORDS (sizeof(KEYWORDS) / sizeof(KEYWORDS[0]))

static bool is_keyword(const char *word) {
    for (uint32_t i = 0; i < NUM_KEYWORDS; i++) {
        if (strcmp(word, KEYWORDS[i]) == 0) return true;
    }
    return false;
}

/* ===== LEXER INITIALIZATION ===== */
void riglex_init(const char *source) {
    lexer_state.source = source;
    lexer_state.pos = 0;
    lexer_state.line = 1;
    lexer_state.col = 1;
}

/* ===== SKIP WHITESPACE ===== */
static void skip_whitespace(void) {
    while (lexer_state.pos < strlen(lexer_state.source)) {
        char c = lexer_state.source[lexer_state.pos];
        if (c == ' ' || c == '\t') {
            lexer_state.pos++;
            lexer_state.col++;
        } else if (c == '\n') {
            lexer_state.pos++;
            lexer_state.line++;
            lexer_state.col = 1;
        } else {
            break;
        }
    }
}

/* ===== SKIP COMMENTS ===== */
static void skip_comments(void) {
    if (lexer_state.pos + 1 < strlen(lexer_state.source)) {
        if (lexer_state.source[lexer_state.pos] == '/' && 
            lexer_state.source[lexer_state.pos + 1] == '/') {
            while (lexer_state.pos < strlen(lexer_state.source) && 
                   lexer_state.source[lexer_state.pos] != '\n') {
                lexer_state.pos++;
            }
        }
        else if (lexer_state.source[lexer_state.pos] == '/' && 
                 lexer_state.source[lexer_state.pos + 1] == '*') {
            lexer_state.pos += 2;
            while (lexer_state.pos + 1 < strlen(lexer_state.source)) {
                if (lexer_state.source[lexer_state.pos] == '*' && 
                    lexer_state.source[lexer_state.pos + 1] == '/') {
                    lexer_state.pos += 2;
                    break;
                }
                lexer_state.pos++;
            }
        }
    }
}

/* ===== NEXT TOKEN ===== */
int riglex_next_token(char *token_buf) {
    skip_whitespace();
    skip_comments();
    skip_whitespace();
    
    if (lexer_state.pos >= strlen(lexer_state.source)) {
        strcpy(token_buf, "");
        return TOK_EOF;
    }
    
    char c = lexer_state.source[lexer_state.pos];
    uint32_t start_col = lexer_state.col;
    
    /* Numbers */
    if (isdigit(c)) {
        uint32_t i = 0;
        while (i < 255 && lexer_state.pos < strlen(lexer_state.source) &&
               (isdigit(lexer_state.source[lexer_state.pos]) || lexer_state.source[lexer_state.pos] == '.')) {
            token_buf[i++] = lexer_state.source[lexer_state.pos++];
            lexer_state.col++;
        }
        token_buf[i] = '\0';
        return strchr(token_buf, '.') ? TOK_FLOAT : TOK_INT;
    }
    
    /* Identifiers and Keywords */
    if (isalpha(c) || c == '_') {
        uint32_t i = 0;
        while (i < 255 && lexer_state.pos < strlen(lexer_state.source) &&
               (isalnum(lexer_state.source[lexer_state.pos]) || lexer_state.source[lexer_state.pos] == '_')) {
            token_buf[i++] = lexer_state.source[lexer_state.pos++];
            lexer_state.col++;
        }
        token_buf[i] = '\0';
        return is_keyword(token_buf) ? TOK_KEYWORD : TOK_IDENT;
    }
    
    /* Strings */
    if (c == '"') {
        uint32_t i = 0;
        token_buf[i++] = lexer_state.source[lexer_state.pos++];
        lexer_state.col++;
        
        while (lexer_state.pos < strlen(lexer_state.source) && lexer_state.source[lexer_state.pos] != '"') {
            token_buf[i++] = lexer_state.source[lexer_state.pos++];
            if (lexer_state.source[lexer_state.pos - 1] == '\\' && lexer_state.pos < strlen(lexer_state.source)) {
                token_buf[i++] = lexer_state.source[lexer_state.pos++];
            }
            lexer_state.col++;
        }
        
        if (lexer_state.pos < strlen(lexer_state.source)) {
            token_buf[i++] = lexer_state.source[lexer_state.pos++];
            lexer_state.col++;
        }
        token_buf[i] = '\0';
        return TOK_STRING;
    }
    
    /* Operators and Punctuation */
    token_buf[0] = c;
    lexer_state.pos++;
    lexer_state.col++;
    token_buf[1] = '\0';
    
    if (strchr("+-*/%&|^~!<>=", c)) {
        if (lexer_state.pos < strlen(lexer_state.source)) {
            char next = lexer_state.source[lexer_state.pos];
            if ((c == '+' && next == '+') || (c == '-' && next == '-') ||
                (c == '<' && next == '<') || (c == '>' && next == '>') ||
                (c == '=' && next == '=') || (c == '!' && next == '=') ||
                (c == '<' && next == '=') || (c == '>' && next == '=') ||
                (c == '&' && next == '&') || (c == '|' && next == '|')) {
                token_buf[1] = next;
                token_buf[2] = '\0';
                lexer_state.pos++;
                lexer_state.col++;
            }
        }
        return TOK_OP;
    }
    
    if (strchr("(){}[];:,.", c)) {
        return TOK_PUNCT;
    }
    
    return TOK_ERROR;
}
