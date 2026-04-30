#ifndef RIGCOM_H
#define RIGCOM_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* ===== CORE CONSTANTS ===== */
#define RIGCOM_VERSION "3.0.0"
#define PHI 1.6180339887498948482
#define MAX_SYMBOLS 100000
#define MAX_FILES 10000
#define MAX_ERRORS 5000
#define MAX_WORKERS 8
#define CACHE_MAGIC 0xDEADBEEF

/* ===== SYMBOL KINDS ===== */
typedef enum {
    SYM_VAR,
    SYM_FUNC,
    SYM_STRUCT,
    SYM_UNION,
    SYM_ENUM,
    SYM_TYPEDEF,
    SYM_MACRO
} SymbolKind;

/* ===== TYPE SYSTEM ===== */
typedef enum {
    TYPE_VOID,
    TYPE_INT8,
    TYPE_INT16,
    TYPE_INT32,
    TYPE_INT64,
    TYPE_UINT8,
    TYPE_UINT16,
    TYPE_UINT32,
    TYPE_UINT64,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_CHAR,
    TYPE_BOOL,
    TYPE_POINTER,
    TYPE_ARRAY,
    TYPE_STRUCT,
    TYPE_UNION,
    TYPE_FUNCTION,
    TYPE_UNKNOWN
} TypeKind;

/* ===== AST NODES ===== */
typedef enum {
    AST_INT_LITERAL,
    AST_FLOAT_LITERAL,
    AST_STRING_LITERAL,
    AST_IDENTIFIER,
    AST_BINOP,
    AST_UNOP,
    AST_CALL,
    AST_ASSIGNMENT,
    AST_VARDEF,
    AST_FUNCDEF,
    AST_RETURN,
    AST_IF,
    AST_WHILE,
    AST_FOR,
    AST_BLOCK,
    AST_STRUCT,
    AST_ENUM,
    AST_CAST
} AstNodeType;

/* ===== TYPE STRUCTURE ===== */
typedef struct Type {
    TypeKind kind;
    struct Type *base;
    uint32_t ptr_depth;
    uint32_t array_size;
    char *struct_name;
} Type;

/* ===== SYMBOL TABLE ===== */
typedef struct {
    char name[256];
    SymbolKind kind;
    Type type;
    bool is_defined;
    bool is_static;
    bool is_extern;
    char file[512];
    uint32_t line;
    uint32_t col;
    uint64_t hash;
} Symbol;

/* ===== AST NODE ===== */
typedef struct AstNode {
    AstNodeType type;
    Type expr_type;
    uint32_t line, col;
    
    union {
        struct { int64_t value; } int_literal;
        struct { double value; } float_literal;
        struct { char *value; } string_literal;
        struct { char *name; } identifier;
        struct { char *op; struct AstNode *left; struct AstNode *right; } binop;
        struct { char *op; struct AstNode *operand; } unop;
        struct { char *name; struct AstNode **args; uint32_t arg_count; } call;
        struct { struct AstNode *lhs; struct AstNode *rhs; } assignment;
        struct { char *name; Type type; struct AstNode *init; } vardef;
        struct { 
            char *name; 
            Type return_type; 
            struct { char *name; Type type; } *params;
            uint32_t param_count;
            struct AstNode *body;
        } funcdef;
        struct { struct AstNode *value; } ret;
        struct { struct AstNode *condition; struct AstNode *then_body; struct AstNode *else_body; } if_stmt;
        struct { struct AstNode *condition; struct AstNode *body; } while_stmt;
        struct { struct AstNode *init; struct AstNode *condition; struct AstNode *update; struct AstNode *body; } for_stmt;
        struct { struct AstNode **stmts; uint32_t count; } block;
        struct { char *name; struct { char *name; Type type; } *fields; uint32_t field_count; } struct_def;
    } data;
} AstNode;

/* ===== IR INSTRUCTION ===== */
typedef enum {
    IR_IMM,
    IR_ADD,
    IR_SUB,
    IR_MUL,
    IR_DIV,
    IR_MOD,
    IR_AND,
    IR_OR,
    IR_XOR,
    IR_SHL,
    IR_SHR,
    IR_LOAD,
    IR_STORE,
    IR_CALL,
    IR_RET,
    IR_LABEL,
    IR_JMP,
    IR_JCond,
    IR_PHI
} IrOpCode;

typedef struct {
    IrOpCode op;
    uint32_t dest;
    uint32_t src1;
    uint32_t src2;
    int64_t imm_val;
    char label[64];
    char symbol[256];
    Type type;
} IrInstruction;

typedef struct {
    IrInstruction *instructions;
    uint32_t count;
    uint32_t capacity;
    char label[64];
} IrBasicBlock;

typedef struct {
    IrBasicBlock *blocks;
    uint32_t block_count;
    uint32_t reg_count;
    char func_name[256];
} IrFunction;

/* ===== ERROR SYSTEM ===== */
typedef enum {
    ERR_SYNTAX,
    ERR_SEMANTIC,
    ERR_TYPE_MISMATCH,
    ERR_UNDEFINED_SYMBOL,
    ERR_REDEFINITION,
    ERR_INCOMPATIBLE_TYPES,
    ERR_INVALID_OPERATION,
    ERR_FILE_NOT_FOUND,
    ERR_DEPENDENCY,
    ERR_INTERNAL
} ErrorKind;

typedef struct {
    ErrorKind kind;
    char message[512];
    char file[512];
    uint32_t line;
    uint32_t col;
    char *suggestion;
    bool is_warning;
} DiagnosticError;

/* ===== PROJECT CONTEXT ===== */
typedef struct {
    Symbol symbols[MAX_SYMBOLS];
    uint32_t symbol_count;
    
    AstNode *ast_roots[MAX_FILES];
    uint32_t ast_count;
    
    IrFunction *ir_funcs;
    uint32_t ir_func_count;
    
    DiagnosticError errors[MAX_ERRORS];
    uint32_t error_count;
    
    char source_files[MAX_FILES][512];
    uint32_t source_count;
    
    char output_dir[512];
    bool debug_mode;
    bool verbose;
} ProjectCtx;

/* ===== BUILD CONFIGURATION ===== */
typedef struct {
    char target[64];
    char optimization[16];
    bool use_simd;
    bool use_native;
    bool parallel_build;
    uint32_t max_workers;
    bool incremental;
} BuildConfig;

/* ===== CACHE SYSTEM ===== */
typedef struct {
    uint64_t file_hash;
    uint64_t content_hash;
    char output_file[512];
    uint64_t timestamp;
} CacheEntry;

typedef struct {
    CacheEntry entries[MAX_FILES];
    uint32_t count;
} CacheContext;

/* ===== FUNCTION DECLARATIONS ===== */

/* Lexer */
void riglex_init(const char *source);
int riglex_next_token(char *token_buf);

/* Parser */
AstNode* rigparse_file(const char *filename);
void rigparse_project(ProjectCtx *proj);

/* Semantic Analyzer */
void rigsema_analyze_project(ProjectCtx *proj);
void rigsema_infer_headers(ProjectCtx *proj);
void rigsema_check_types(ProjectCtx *proj);
void rigsema_resolve_symbols(ProjectCtx *proj);
void rigsema_suggest_fixes(DiagnosticError *err, ProjectCtx *proj);

/* IR Generator */
void rigir_generate(ProjectCtx *proj);
void rigir_optimize(ProjectCtx *proj);
void rigir_emit_llvm(ProjectCtx *proj, const char *output);
void rigir_emit_arm64(ProjectCtx *proj, const char *output);

/* Backend */
void rigback_compile_llvm(ProjectCtx *proj, BuildConfig *config);
void rigback_compile_native(ProjectCtx *proj, BuildConfig *config);
void rigback_parallelize(ProjectCtx *proj, BuildConfig *config);

/* Cache System */
void rigcache_init(CacheContext *cache);
bool rigcache_is_dirty(CacheContext *cache, const char *file);
void rigcache_update(CacheContext *cache, const char *file);
void rigcache_save(CacheContext *cache, const char *path);

/* Diagnostic */
void rigdiag_print_error(DiagnosticError *err);
void rigdiag_print_summary(ProjectCtx *proj);
void rigdiag_suggest(ProjectCtx *proj, const char *symbol);

#endif // RIGCOM_H
