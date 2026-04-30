#include "../../include/rigcom.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <openssl/sha.h>

/* ===== CACHE INITIALIZATION ===== */
void rigcache_init(CacheContext *cache) {
    cache->count = 0;
    memset(cache->entries, 0, sizeof(cache->entries));
}

/* ===== FILE HASH COMPUTATION (SHA256) ===== */
static uint64_t compute_file_hash(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return 0;
    
    unsigned char hash[SHA256_DIGEST_LENGTH];
    unsigned char buffer[4096];
    SHA256_CTX sha_ctx;
    SHA256_Init(&sha_ctx);
    
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), f)) > 0) {
        SHA256_Update(&sha_ctx, buffer, bytes);
    }
    SHA256_Final(hash, &sha_ctx);
    fclose(f);
    
    /* Convert first 8 bytes to uint64 */
    uint64_t result = 0;
    for (int i = 0; i < 8; i++) {
        result = (result << 8) | hash[i];
    }
    return result;
}

/* ===== CHECK IF FILE HAS CHANGED ===== */
bool rigcache_is_dirty(CacheContext *cache, const char *file) {
    uint64_t current_hash = compute_file_hash(file);
    
    for (uint32_t i = 0; i < cache->count; i++) {
        if (strcmp(cache->entries[i].output_file, file) == 0) {
            return cache->entries[i].content_hash != current_hash;
        }
    }
    
    return true; /* Not in cache = dirty (needs recompilation) */
}

/* ===== UPDATE CACHE ENTRY ===== */
void rigcache_update(CacheContext *cache, const char *file) {
    if (cache->count >= MAX_FILES) return;
    
    uint64_t hash = compute_file_hash(file);
    struct stat st;
    stat(file, &st);
    
    /* Check if already cached */
    for (uint32_t i = 0; i < cache->count; i++) {
        if (strcmp(cache->entries[i].output_file, file) == 0) {
            cache->entries[i].content_hash = hash;
            cache->entries[i].timestamp = st.st_mtime;
            return;
        }
    }
    
    /* Add new entry */
    CacheEntry *entry = &cache->entries[cache->count++];
    strncpy(entry->output_file, file, 511);
    entry->content_hash = hash;
    entry->timestamp = st.st_mtime;
}

/* ===== PERSIST CACHE TO DISK ===== */
void rigcache_save(CacheContext *cache, const char *path) {
    FILE *f = fopen(path, "wb");
    if (!f) return;
    
    /* Write magic number */
    uint32_t magic = CACHE_MAGIC;
    fwrite(&magic, sizeof(magic), 1, f);
    
    /* Write cache version */
    uint32_t version = 1;
    fwrite(&version, sizeof(version), 1, f);
    
    /* Write entry count */
    fwrite(&cache->count, sizeof(cache->count), 1, f);
    
    /* Write entries */
    for (uint32_t i = 0; i < cache->count; i++) {
        CacheEntry *entry = &cache->entries[i];
        fwrite(entry->output_file, 512, 1, f);
        fwrite(&entry->content_hash, sizeof(entry->content_hash), 1, f);
        fwrite(&entry->file_hash, sizeof(entry->file_hash), 1, f);
        fwrite(&entry->timestamp, sizeof(entry->timestamp), 1, f);
    }
    
    fclose(f);
    printf("\033[92m[CACHE]\033[0m Saved %u entries to %s\n", cache->count, path);
}

/* ===== LOAD CACHE FROM DISK ===== */
void rigcache_load(CacheContext *cache, const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return;
    
    uint32_t magic, version;
    if (fread(&magic, sizeof(magic), 1, f) != 1 || magic != CACHE_MAGIC) {
        fclose(f);
        return;
    }
    
    if (fread(&version, sizeof(version), 1, f) != 1 || version != 1) {
        fclose(f);
        return;
    }
    
    fread(&cache->count, sizeof(cache->count), 1, f);
    
    for (uint32_t i = 0; i < cache->count && i < MAX_FILES; i++) {
        CacheEntry *entry = &cache->entries[i];
        fread(entry->output_file, 512, 1, f);
        fread(&entry->content_hash, sizeof(entry->content_hash), 1, f);
        fread(&entry->file_hash, sizeof(entry->file_hash), 1, f);
        fread(&entry->timestamp, sizeof(entry->timestamp), 1, f);
    }
    
    fclose(f);
    printf("\033[92m[CACHE]\033[0m Loaded %u entries from %s\n", cache->count, path);
}
