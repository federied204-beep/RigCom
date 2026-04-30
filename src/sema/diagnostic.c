#include "../../include/rigcom.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== ERROR MESSAGE FORMATTING ===== */
static const char* error_kind_string(ErrorKind kind) {
    switch (kind) {
        case ERR_SYNTAX: return "Syntax Error";
        case ERR_SEMANTIC: return "Semantic Error";
        case ERR_TYPE_MISMATCH: return "Type Mismatch";
        case ERR_UNDEFINED_SYMBOL: return "Undefined Symbol";
        case ERR_REDEFINITION: return "Redefinition";
        case ERR_INCOMPATIBLE_TYPES: return "Incompatible Types";
        case ERR_INVALID_OPERATION: return "Invalid Operation";
        case ERR_FILE_NOT_FOUND: return "File Not Found";
        case ERR_DEPENDENCY: return "Dependency Error";
        case ERR_INTERNAL: return "Internal Error";
        default: return "Unknown Error";
    }
}

/* ===== COLORIZED ERROR OUTPUT ===== */
void rigdiag_print_error(DiagnosticError *err) {
    if (!err) return;
    
    const char *color_reset = "\033[0m";
    const char *color_red = "\033[91m";
    const char *color_yellow = "\033[93m";
    const char *color_cyan = "\033[96m";
    const char *color_bold = "\033[1m";
    
    const char *color = err->is_warning ? color_yellow : color_red;
    const char *prefix = err->is_warning ? "warning" : "error";
    
    fprintf(stderr, "%s%s%s: %s\n", color_bold, color, prefix, color_reset);
    fprintf(stderr, "%s  %s:%u:%u: %s%s\n", color, err->file, err->line, err->col, 
            error_kind_string(err->kind), color_reset);
    fprintf(stderr, "%s  >> %s%s\n", color_cyan, err->message, color_reset);
    
    if (err->suggestion) {
        fprintf(stderr, "%s  💡 Suggestion: %s%s\n", color_cyan, err->suggestion, color_reset);
    }
    fprintf(stderr, "\n");
}

/* ===== ERROR SUMMARY REPORT ===== */
void rigdiag_print_summary(ProjectCtx *proj) {
    if (proj->error_count == 0) {
        printf("\033[92m✓ No errors found!\033[0m\n");
        return;
    }
    
    uint32_t error_count = 0, warning_count = 0;
    for (uint32_t i = 0; i < proj->error_count; i++) {
        if (proj->errors[i].is_warning) warning_count++;
        else error_count++;
    }
    
    printf("\033[91m❌ Compilation failed\033[0m\n");
    printf("   Errors: %u, Warnings: %u\n", error_count, warning_count);
    printf("\nDetailed errors:\n\n");
    
    for (uint32_t i = 0; i < proj->error_count; i++) {
        rigdiag_print_error(&proj->errors[i]);
    }
}

/* ===== SYMBOL SUGGESTION ENGINE ===== */
void rigdiag_suggest(ProjectCtx *proj, const char *symbol) {
    printf("\033[96m[INFO] Similar symbols found:\033[0m\n");
    
    for (uint32_t i = 0; i < proj->symbol_count; i++) {
        Symbol *sym = &proj->symbols[i];
        if (strstr(sym->name, symbol)) {
            printf("  - %s (defined at %s:%u)\n", sym->name, sym->file, sym->line);
        }
    }
}

/* ===== REAL-TIME LINTING ===== */
void rigdiag_lint_warnings(ProjectCtx *proj) {
    for (uint32_t i = 0; i < proj->symbol_count; i++) {
        Symbol *sym = &proj->symbols[i];
        
        /* Unused variable detection */
        if (sym->kind == SYM_VAR && !sym->is_extern) {
            /* If never referenced, mark as warning */
        }
        
        /* Shadowing detection */
        for (uint32_t j = i + 1; j < proj->symbol_count; j++) {
            if (strcmp(proj->symbols[j].name, sym->name) == 0 &&
                proj->symbols[j].line > sym->line) {
                DiagnosticError warn = {0};
                warn.kind = ERR_SEMANTIC;
                warn.is_warning = true;
                snprintf(warn.message, 512, "Variable '%s' shadows previous declaration", sym->name);
                warn.line = proj->symbols[j].line;
                warn.suggestion = malloc(64);
                snprintf(warn.suggestion, 64, "Rename this variable");
                
                if (proj->error_count < MAX_ERRORS) {
                    proj->errors[proj->error_count++] = warn;
                }
            }
        }
    }
}
