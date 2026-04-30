#include "../../include/rigcom.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== PLATFORM DETECTION ===== */
typedef enum {
    PLATFORM_LINUX_ARM64,
    PLATFORM_ANDROID_ARM64,
    PLATFORM_MACOS_ARM64,
    PLATFORM_WINDOWS_ARM64,
    PLATFORM_LINUX_X86_64,
    PLATFORM_UNKNOWN
} TargetPlatform;

static TargetPlatform detect_platform(void) {
    #if defined(__ANDROID__)
        return PLATFORM_ANDROID_ARM64;
    #elif defined(__aarch64__) && defined(__linux__)
        return PLATFORM_LINUX_ARM64;
    #elif defined(__aarch64__) && defined(__APPLE__)
        return PLATFORM_MACOS_ARM64;
    #elif defined(__aarch64__) && defined(_WIN32)
        return PLATFORM_WINDOWS_ARM64;
    #elif defined(__x86_64__) && defined(__linux__)
        return PLATFORM_LINUX_X86_64;
    #else
        return PLATFORM_UNKNOWN;
    #endif
}

static const char* platform_to_string(TargetPlatform p) {
    switch (p) {
        case PLATFORM_LINUX_ARM64: return "aarch64-linux-gnu";
        case PLATFORM_ANDROID_ARM64: return "aarch64-linux-android";
        case PLATFORM_MACOS_ARM64: return "aarch64-apple-darwin";
        case PLATFORM_WINDOWS_ARM64: return "aarch64-pc-windows-msvc";
        case PLATFORM_LINUX_X86_64: return "x86_64-linux-gnu";
        default: return "unknown";
    }
}

static const char* platform_to_march(TargetPlatform p) {
    switch (p) {
        case PLATFORM_LINUX_ARM64:
        case PLATFORM_ANDROID_ARM64:
            return "armv8-a+simd+crypto";
        case PLATFORM_MACOS_ARM64:
            return "armv8.5-a+simd";
        case PLATFORM_WINDOWS_ARM64:
            return "armv8-a";
        case PLATFORM_LINUX_X86_64:
            return "x86-64-v3";
        default:
            return "generic";
    }
}

/* ===== CROSS-PLATFORM COMPILATION ===== */
void rigcross_detect_and_setup(BuildConfig *config) {
    TargetPlatform current = detect_platform();
    
    strncpy(config->target, platform_to_string(current), 63);
    
    printf("\033[96m[PLATFORM]\033[0m Detected: %s\n", platform_to_string(current));
    printf("\033[96m[MARCH]\033[0m Using: %s\n", platform_to_march(current));
    
    /* Platform-specific optimizations */
    switch (current) {
        case PLATFORM_ANDROID_ARM64:
            /* Android-specific optimizations */
            config->use_simd = true;
            config->max_workers = 8; /* Snapdragon typical core count */
            config->parallel_build = true;
            printf("\033[92m[OPTIMIZATION]\033[0m NEON SIMD + Parallel (8 workers)\n");
            break;
            
        case PLATFORM_MACOS_ARM64:
            config->use_simd = true;
            config->max_workers = 8;
            printf("\033[92m[OPTIMIZATION]\033[0m macOS ARM64 optimizations\n");
            break;
            
        case PLATFORM_LINUX_ARM64:
            config->use_simd = true;
            config->max_workers = 8;
            printf("\033[92m[OPTIMIZATION]\033[0m Linux ARM64 optimizations\n");
            break;
            
        case PLATFORM_LINUX_X86_64:
            config->max_workers = 16; /* x86-64 can handle more parallelism */
            printf("\033[92m[OPTIMIZATION]\033[0m x86-64 AVX2/AVX-512\n");
            break;
            
        default:
            config->max_workers = 4;
            printf("\033[93m[WARNING]\033[0m Unknown platform, using conservative settings\n");
    }
}

/* ===== GENERATE PLATFORM-SPECIFIC COMPILATION COMMAND ===== */
char* rigcross_generate_compile_cmd(const char *source_file, const char *output_file, BuildConfig *config) {
    static char cmd[2048];
    
    const char *march = platform_to_march(detect_platform());
    
    snprintf(cmd, 2048,
            "clang -O%s -march=%s "
            "-ffunction-sections -fdata-sections "
            "-Wl,--gc-sections "
            "%s %s %s "
            "-c %s -o %s",
            config->optimization,
            march,
            config->use_simd ? "-fvectorize" : "",
            config->debug_mode ? "-g" : "-s",
            config->parallel_build ? "-flto" : "",
            source_file,
            output_file);
    
    return cmd;
}

/* ===== LANGUAGE SUPPORT: DETECT SOURCE LANGUAGE ===== */
typedef enum {
    LANG_C,
    LANG_RIGC,
    LANG_UNKNOWN
} SourceLanguage;

static SourceLanguage detect_language(const char *filename) {
    const char *ext = strrchr(filename, '.');
    if (!ext) return LANG_UNKNOWN;
    
    if (strcmp(ext, ".c") == 0) return LANG_C;
    if (strcmp(ext, ".h") == 0) return LANG_C;
    if (strcmp(ext, ".rigc") == 0) return LANG_RIGC;
    
    return LANG_UNKNOWN;
}

/* ===== MULTI-LANGUAGE PREPROCESSING ===== */
void rigcross_preprocess_source(const char *input, const char *output, BuildConfig *config) {
    FILE *in = fopen(input, "r");
    FILE *out = fopen(output, "w");
    
    if (!in || !out) return;
    
    char line[512];
    while (fgets(line, sizeof(line), in)) {
        /* Skip RigC-specific pragmas on non-RigC platforms */
        if (strstr(line, "#pragma rigc")) continue;
        
        /* Inject platform definitions */
        if (strstr(line, "#include")) {
            fprintf(out, "/* Platform: %s */\n", platform_to_string(detect_platform()));
        }
        
        fprintf(out, "%s", line);
    }
    
    fclose(in);
    fclose(out);
}
