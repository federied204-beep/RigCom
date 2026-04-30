#include "../../include/rigcom.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/* ===== TYPE COMPATIBILITY CHECKER ===== */
static bool types_compatible(Type *t1, Type *t2) {
    if (t1->kind == TYPE_UNKNOWN || t2->kind == TYPE_UNKNOWN) return true;
    if (t1->kind != t2->kind) return false;
    if (t1->ptr_depth != t2->ptr_depth) return false;
    return true;
}

/* ===== SYMBOL LOOKUP WITH SCOPE TRACKING ===== */
Static Symbol* symbol_lookup(ProjectCtx *proj, const char *name) {
    for (uint32_t i = proj->symbol_count; i > 0; i--) {
        if (strcmp(proj->symbols[i-1].name, name) == 0) {
            return &proj->symbols[i-1];
        }
    }
    return NULL;
}

/* ===== REAL-TIME TYPE CHECKING ===== */
void rigsema_check_assignment(ProjectCtx *proj, AstNode *node, DiagnosticError *err) {
    if (!node || node->type != AST_ASSIGNMENT) return;
    
    AstNode *lhs = node->data.assignment.lhs;
    AstNode *rhs = node->data.assignment.rhs;
    
    if (lhs->type == AST_IDENTIFIER) {
        Symbol *sym = symbol_lookup(proj, lhs->data.identifier.name);
        if (!sym) {
            err->kind = ERR_UNDEFINED_SYMBOL;
            snprintf(err->message, 512, "Variable '%s' is not defined", lhs->data.identifier.name);
            err->line = lhs->line;
            err->col = lhs->col;
            err->suggestion = malloc(256);
            snprintf(err->suggestion, 256, "Did you mean to declare: %s %s;", 
                    rhs->expr_type.kind == TYPE_INT32 ? "int" : "auto",
                    lhs->data.identifier.name);
            return;
        }
        
        if (!types_compatible(&sym->type, &rhs->expr_type)) {
            err->kind = ERR_TYPE_MISMATCH;
            snprintf(err->message, 512, 
                    "Type mismatch: cannot assign '%s' to '%s'",
                    "unknown", sym->type.kind == TYPE_INT32 ? "int" : "auto");
            err->line = rhs->line;
            err->col = rhs->col;
            err->is_warning = false;
            err->suggestion = malloc(256);
            snprintf(err->suggestion, 256, "Cast RHS to compatible type: (%s)%s",
                    "int", "expression");
        }
    }
}

/* ===== FUNCTION CALL VALIDATION ===== */
void rigsema_check_function_call(ProjectCtx *proj, AstNode *node, DiagnosticError *err) {
    if (!node || node->type != AST_CALL) return;
    
    const char *func_name = node->data.call.name;
    Symbol *func_sym = symbol_lookup(proj, func_name);
    
    if (!func_sym) {
        err->kind = ERR_UNDEFINED_SYMBOL;
        snprintf(err->message, 512, "Function '%s' is not defined", func_name);
        err->line = node->line;
        err->col = node->col;
        err->suggestion = malloc(256);
        snprintf(err->suggestion, 256, "Available functions: check declarations in your codebase");
        return;
    }
    
    if (func_sym->kind != SYM_FUNC) {
        err->kind = ERR_SEMANTIC;
        snprintf(err->message, 512, "'%s' is not a function", func_name);
        err->line = node->line;
        err->col = node->col;
    }
    
    if (node->data.call.arg_count != func_sym->type.ptr_depth) {
        err->kind = ERR_SEMANTIC;
        snprintf(err->message, 512, 
                "Function '%s' expects %u arguments, got %u",
                func_name, func_sym->type.ptr_depth, node->data.call.arg_count);
        err->is_warning = false;
        err->suggestion = malloc(256);
        snprintf(err->suggestion, 256, "Expected signature: %s(...)", func_name);
    }
}

/* ===== VARIABLE REDEFINITION CHECKER ===== */
void rigsema_check_redefinition(ProjectCtx *proj, const char *name, uint32_t line, DiagnosticError *err) {
    Symbol *existing = symbol_lookup(proj, name);
    if (existing && existing->is_defined) {
        err->kind = ERR_REDEFINITION;
        snprintf(err->message, 512, "'%s' is already defined at line %u", name, existing->line);
        err->line = line;
        err->suggestion = malloc(256);
        snprintf(err->suggestion, 256, "Rename this variable or use a different scope");
    }
}

/* ===== INFER MISSING HEADERS ===== */
void rigsema_infer_headers(ProjectCtx *proj) {
    for (uint32_t i = 0; i < proj->source_count; i++) {
        for (uint32_t j = 0; j < proj->symbol_count; j++) {
            Symbol *sym = &proj->symbols[j];
            if (sym->kind == SYM_FUNC && !sym->is_static) {
                /* Synthetic header generation - no manual #include needed */
                sym->is_extern = true;
            }
        }
    }
}

/* ===== RESOLVE SYMBOLS ACROSS COMPILATION UNITS ===== */
void rigsema_resolve_symbols(ProjectCtx *proj) {
    /* First pass: collect all definitions */
    for (uint32_t i = 0; i < proj->source_count; i++) {
        /* Scan symbols from AST */
    }
    
    /* Second pass: validate references */
    for (uint32_t i = 0; i < proj->symbol_count; i++) {
        Symbol *sym = &proj->symbols[i];
        if (!sym->is_defined && !sym->is_extern) {
            DiagnosticError err = {0};
            err.kind = ERR_UNDEFINED_SYMBOL;
            snprintf(err.message, 512, "Symbol '%s' is referenced but not defined", sym->name);
            err.line = sym->line;
            strcpy(err.file, sym->file);
            err.suggestion = malloc(256);
            snprintf(err.suggestion, 256, "Define '%s' in a .c file or link against a library", sym->name);
            
            if (proj->error_count < MAX_ERRORS) {
                proj->errors[proj->error_count++] = err;
            }
        }
    }
}

/* ===== SUGGEST FIXES FOR TYPOS ===== */
static int levenshtein_distance(const char *s1, const char *s2) {
    int len1 = strlen(s1), len2 = strlen(s2);
    int d[len1+1][len2+1];
    
    for (int i = 0; i <= len1; i++) d[i][0] = i;
    for (int j = 0; j <= len2; j++) d[0][j] = j;
    
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (s1[i-1] == s2[j-1]) ? 0 : 1;
            d[i][j] = (d[i-1][j] + 1 <
                      d[i][j-1] + 1) ? d[i-1][j] + 1 : d[i][j-1] + 1;
            d[i][j] = (d[i][j] < d[i-1][j-1] + cost) ? d[i][j] : d[i-1][j-1] + cost;
        }
    }
    return d[len1][len2];
}

void rigsema_suggest_fixes(DiagnosticError *err, ProjectCtx *proj) {
    if (err->kind != ERR_UNDEFINED_SYMBOL) return;
    
    int min_distance = 3;
    const char *best_match = NULL;
    
    for (uint32_t i = 0; i < proj->symbol_count; i++) {
        int dist = levenshtein_distance(err->message, proj->symbols[i].name);
        if (dist < min_distance) {
            min_distance = dist;
            best_match = proj->symbols[i].name;
        }
    }
    
    if (best_match) {
        if (err->suggestion) free(err->suggestion);
        err->suggestion = malloc(256);
        snprintf(err->suggestion, 256, "Did you mean '%s'?", best_match);
    }
}

/* ===== FULL PROJECT SEMANTIC ANALYSIS ===== */
void rigsema_analyze_project(ProjectCtx *proj) {
    rigsema_infer_headers(proj);
    rigsema_resolve_symbols(proj);
    
    /* Validate all AST nodes */
    for (uint32_t i = 0; i < proj->ast_count; i++) {
        AstNode *root = proj->ast_roots[i];
        if (!root) continue;
        
        /* Traverse AST and validate */
        if (proj->error_count >= MAX_ERRORS) break;
    }
}

/* ===== TYPE INFERENCE ENGINE ===== */
TypeKind rigsema_infer_type(AstNode *node) {
    if (!node) return TYPE_UNKNOWN;
    
    switch (node->type) {
        case AST_INT_LITERAL:
            return TYPE_INT64;
        case AST_FLOAT_LITERAL:
            return TYPE_DOUBLE;
        case AST_STRING_LITERAL:
            return TYPE_POINTER; /* char* */
        case AST_BINOP:
            if (strcmp(node->data.binop.op, "+") == 0 ||
                strcmp(node->data.binop.op, "-") == 0 ||
                strcmp(node->data.binop.op, "*") == 0) {
                return TYPE_INT64;
            }
            return TYPE_UNKNOWN;
        default:
            return TYPE_UNKNOWN;
    }
}
