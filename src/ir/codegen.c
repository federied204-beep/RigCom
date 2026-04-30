#include "../../include/rigcom.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== IR BASIC BLOCK MANAGEMENT ===== */
static IrBasicBlock* ir_create_block(IrFunction *func, const char *label) {
    if (func->block_count >= 1000) return NULL;
    
    IrBasicBlock *block = &func->blocks[func->block_count++];
    strncpy(block->label, label, 63);
    block->instructions = malloc(sizeof(IrInstruction) * 256);
    block->count = 0;
    block->capacity = 256;
    return block;
}

/* ===== IR INSTRUCTION EMISSION ===== */
static void ir_emit(IrBasicBlock *block, IrOpCode op, uint32_t dest, uint32_t src1, uint32_t src2) {
    if (block->count >= block->capacity) {
        block->capacity *= 2;
        block->instructions = realloc(block->instructions, sizeof(IrInstruction) * block->capacity);
    }
    
    IrInstruction *instr = &block->instructions[block->count++];
    instr->op = op;
    instr->dest = dest;
    instr->src1 = src1;
    instr->src2 = src2;
    instr->type.kind = TYPE_INT64;
}

/* ===== GENERATE IR FROM AST ===== */
void rigir_generate(ProjectCtx *proj) {
    proj->ir_funcs = malloc(sizeof(IrFunction) * proj->ast_count);
    proj->ir_func_count = 0;
    
    for (uint32_t i = 0; i < proj->ast_count; i++) {
        AstNode *root = proj->ast_roots[i];
        if (!root || root->type != AST_FUNCDEF) continue;
        
        IrFunction *func = &proj->ir_funcs[proj->ir_func_count++];
        strncpy(func->func_name, root->data.funcdef.name, 255);
        func->blocks = malloc(sizeof(IrBasicBlock) * 100);
        func->block_count = 0;
        func->reg_count = 0;
        
        /* Create entry block */
        IrBasicBlock *entry = ir_create_block(func, "entry");
        
        /* Generate IR for function body */
        if (root->data.funcdef.body) {
            /* Traverse AST and emit IR */
            AstNode *body = root->data.funcdef.body;
            if (body->type == AST_BLOCK) {
                for (uint32_t j = 0; j < body->data.block.count; j++) {
                    /* Process each statement */
                }
            }
        }
        
        /* Add return instruction */
        ir_emit(entry, IR_RET, 0, 0, 0);
    }
}

/* ===== IR OPTIMIZATION: DEAD CODE ELIMINATION ===== */
void rigir_optimize(ProjectCtx *proj) {
    for (uint32_t f = 0; f < proj->ir_func_count; f++) {
        IrFunction *func = &proj->ir_funcs[f];
        
        for (uint32_t b = 0; b < func->block_count; b++) {
            IrBasicBlock *block = &func->blocks[b];
            
            /* Mark live registers */
            bool *live = calloc(func->reg_count, sizeof(bool));
            
            /* Backward pass: mark registers used */
            for (int i = (int)block->count - 1; i >= 0; i--) {
                IrInstruction *instr = &block->instructions[i];
                if (instr->src1 < func->reg_count) live[instr->src1] = true;
                if (instr->src2 < func->reg_count) live[instr->src2] = true;
            }
            
            /* Forward pass: remove dead assignments */
            uint32_t write_idx = 0;
            for (uint32_t i = 0; i < block->count; i++) {
                IrInstruction *instr = &block->instructions[i];
                if (instr->dest < func->reg_count && !live[instr->dest]) {
                    continue; /* Skip dead assignment */
                }
                block->instructions[write_idx++] = *instr;
            }
            block->count = write_idx;
            free(live);
        }
    }
}

/* ===== EMIT LLVM IR TEXT ===== */
void rigir_emit_llvm(ProjectCtx *proj, const char *output) {
    FILE *f = fopen(output, "w");
    if (!f) return;
    
    fprintf(f, "; RigCom LLVM IR - Auto-generated\n");
    fprintf(f, "target triple = \"aarch64-unknown-linux-android\"\n");
    fprintf(f, "target datalayout = \"e-m:e-i8:8:32-i16:16:32-i64:64-i128:128-n32:64-S128\"\n\n");
    
    for (uint32_t i = 0; i < proj->ir_func_count; i++) {
        IrFunction *func = &proj->ir_funcs[i];
        fprintf(f, "define i64 @%s() {\n", func->func_name);
        
        for (uint32_t b = 0; b < func->block_count; b++) {
            IrBasicBlock *block = &func->blocks[b];
            fprintf(f, "%s:\n", block->label);
            
            for (uint32_t j = 0; j < block->count; j++) {
                IrInstruction *instr = &block->instructions[j];
                fprintf(f, "  ");
                
                switch (instr->op) {
                    case IR_IMM:
                        fprintf(f, "%%r%u = load i64, i64* %%var.%lu\n", instr->dest, instr->imm_val);
                        break;
                    case IR_ADD:
                        fprintf(f, "%%r%u = add i64 %%r%u, %%r%u\n", instr->dest, instr->src1, instr->src2);
                        break;
                    case IR_RET:
                        fprintf(f, "ret void\n");
                        break;
                    default:
                        fprintf(f, "; IR opcode %d\n", instr->op);
                }
            }
        }
        fprintf(f, "}\n\n");
    }
    fclose(f);
}

/* ===== EMIT ARM64 ASSEMBLY ===== */
void rigir_emit_arm64(ProjectCtx *proj, const char *output) {
    FILE *f = fopen(output, "w");
    if (!f) return;
    
    fprintf(f, "; RigCom ARM64 Assembly - Snapdragon 7 Gen 3\n");
    fprintf(f, "; NEON + Crypto Extensions\n\n");
    
    for (uint32_t i = 0; i < proj->ir_func_count; i++) {
        IrFunction *func = &proj->ir_funcs[i];
        fprintf(f, ".globl %s\n%s:\n", func->func_name, func->func_name);
        fprintf(f, "  stp x29, x30, [sp, #-16]!\n");
        fprintf(f, "  mov x29, sp\n\n");
        
        /* Emit basic ARM64 instructions */
        fprintf(f, "  ; Function body\n");
        fprintf(f, "  mov w0, #0\n");
        fprintf(f, "  ldp x29, x30, [sp], #16\n");
        fprintf(f, "  ret\n\n");
    }
    fclose(f);
}
