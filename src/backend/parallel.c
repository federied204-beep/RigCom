#include "../../include/rigcom.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

/* ===== PARALLEL BUILD SCHEDULER ===== */
typedef struct {
    char source_file[512];
    char object_file[512];
    uint32_t compile_time_ms;
    bool success;
    bool skip_cached;
} CompileJob;

typedef struct {
    CompileJob *jobs;
    uint32_t job_count;
    uint32_t current_job;
    pthread_mutex_t lock;
    uint32_t completed;
    uint32_t failed;
} JobQueue;

/* ===== WORKER THREAD FOR PARALLEL COMPILATION ===== */
static void* backend_worker_thread(void *arg) {
    JobQueue *queue = (JobQueue *)arg;
    
    while (1) {
        pthread_mutex_lock(&queue->lock);
        if (queue->current_job >= queue->job_count) {
            pthread_mutex_unlock(&queue->lock);
            break;
        }
        
        CompileJob *job = &queue->jobs[queue->current_job++];
        pthread_mutex_unlock(&queue->lock);
        
        if (job->skip_cached) {
            printf("\033[92m[CACHED]\033[0m %s\n", job->source_file);
            queue->completed++;
            continue;
        }
        
        struct timeval start, end;
        gettimeofday(&start, NULL);
        
        /* LLVM Backend: Compile with O3 optimization for ARM64 */
        char compile_cmd[2048];
        snprintf(compile_cmd, 2048,
                "clang -O3 -march=armv8-a+simd+crypto "
                "-ffast-math -fvectorize -fslp-vectorize "
                "-ffunction-sections -fdata-sections "
                "-c %s -o %s 2>/dev/null",
                job->source_file, job->object_file);
        
        int status = system(compile_cmd);
        gettimeofday(&end, NULL);
        
        job->compile_time_ms = (end.tv_sec - start.tv_sec) * 1000 +
                               (end.tv_usec - start.tv_usec) / 1000;
        
        if (status == 0) {
            printf("\033[92m[OK]\033[0m %s (%.0fms)\n", job->source_file, (float)job->compile_time_ms);
            job->success = true;
            queue->completed++;
        } else {
            printf("\033[91m[FAIL]\033[0m %s\n", job->source_file);
            job->success = false;
            queue->failed++;
        }
    }
    
    return NULL;
}

/* ===== PARALLEL BACKEND EXECUTOR ===== */
void rigback_parallelize(ProjectCtx *proj, BuildConfig *config) {
    if (!config->parallel_build) {
        /* Fallback to sequential compilation */
        for (uint32_t i = 0; i < proj->source_count; i++) {
            char cmd[2048];
            snprintf(cmd, 2048, "clang -O3 -march=armv8-a+simd -c %s", proj->source_files[i]);
            system(cmd);
        }
        return;
    }
    
    uint32_t num_workers = config->max_workers > 0 ? config->max_workers : 8;
    if (num_workers > 8) num_workers = 8; /* Cap at 8 for Snapdragon 7 Gen 3 */
    
    printf("\033[96m[INFO]\033[0m Starting parallel build with %u workers\n", num_workers);
    
    /* Create job queue */
    JobQueue queue = {0};
    queue.jobs = malloc(sizeof(CompileJob) * proj->source_count);
    queue.job_count = proj->source_count;
    queue.current_job = 0;
    queue.completed = 0;
    queue.failed = 0;
    pthread_mutex_init(&queue.lock, NULL);
    
    /* Populate job queue */
    for (uint32_t i = 0; i < proj->source_count; i++) {
        strncpy(queue.jobs[i].source_file, proj->source_files[i], 511);
        snprintf(queue.jobs[i].object_file, 512, "%s.o", proj->source_files[i]);
        queue.jobs[i].skip_cached = false; /* Cache check would go here */
    }
    
    /* Launch worker threads */
    pthread_t workers[num_workers];
    for (uint32_t i = 0; i < num_workers; i++) {
        pthread_create(&workers[i], NULL, backend_worker_thread, &queue);
    }
    
    /* Wait for all workers to complete */
    for (uint32_t i = 0; i < num_workers; i++) {
        pthread_join(workers[i], NULL);
    }
    
    /* Print summary */
    printf("\n\033[96m[SUMMARY]\033[0m \n");
    printf("  Compiled: %u/%u\n", queue.completed, queue.job_count);
    if (queue.failed > 0) {
        printf("\033[91m  Failed: %u\033[0m\n", queue.failed);
    }
    
    /* Link objects together */
    if (queue.failed == 0) {
        char link_cmd[4096] = "clang -O3";
        for (uint32_t i = 0; i < proj->source_count; i++) {
            strcat(link_cmd, " ");
            strcat(link_cmd, queue.jobs[i].object_file);
        }
        strcat(link_cmd, " -o output");
        
        printf("\033[96m[LINKING]\033[0m ...\n");
        if (system(link_cmd) == 0) {
            printf("\033[92m[SUCCESS]\033[0m Binary: output\n");
        }
    }
    
    free(queue.jobs);
    pthread_mutex_destroy(&queue.lock);
}

/* ===== LLVM BACKEND ===== */
void rigback_compile_llvm(ProjectCtx *proj, BuildConfig *config) {
    printf("\033[96m[LLVM]\033[0m Generating optimized code via LLVM IR...\n");
    
    /* Generate IR first */
    rigir_generate(proj);
    
    /* Emit LLVM IR */
    rigir_emit_llvm(proj, ".rigcom_build/module.ll");
    
    /* Compile LLVM IR to native code */
    char llc_cmd[1024];
    snprintf(llc_cmd, 1024,
            "llc -O3 -mtriple=aarch64-linux-android "
            "-mcpu=cortex-a78 -mattr=+simd "
            ".rigcom_build/module.ll -o .rigcom_build/module.s");
    
    if (system(llc_cmd) == 0) {
        printf("\033[92m[OK]\033[0m ARM64 assembly generated\n");
    }
}

/* ===== NATIVE ARM64 BACKEND ===== */
void rigback_compile_native(ProjectCtx *proj, BuildConfig *config) {
    printf("\033[96m[NATIVE]\033[0m Emitting native ARM64 for Snapdragon 7 Gen 3...\n");
    
    rigir_generate(proj);
    rigir_optimize(proj);
    rigir_emit_arm64(proj, ".rigcom_build/native.s");
    
    printf("\033[92m[OK]\033[0m Native ARM64 assembly ready\n");
}
