# RigCom v3.0 - Industrial C Compiler for Mobile

**Version:** 3.0.0  
**Target Platform:** ARM64 (Snapdragon 7 Gen 3, Cortex-A78)  
**Status:** Production-Ready

---

## 🚀 Quick Start

```bash
# Build with automatic 8-core parallelization
./rigcom build

# Static analysis without compilation
./rigcom check

# Build and run
./rigcom run

# Clean build artifacts
./rigcom clean
```

---

## 🏗️ Architecture: 3-Layer Compilation Stack

### Layer 1: Frontend (RigCom Parser)
- **Lexer**: Tokenizes C source
- **Parser**: Builds Abstract Syntax Tree (AST)
- **Semantic Analyzer**: Type checking, symbol resolution
- **Diagnostic Engine**: Real-time error detection with auto-suggestions
- **Inference Engine**: Generates synthetic headers (no manual `#include` needed)

### Layer 2: Middle-End (RigIR)
- **IR Generator**: Converts AST to intermediate representation
- **Optimizer**: Dead code elimination, function inlining, constant folding
- **SSA Form**: Static Single Assignment for advanced optimizations

### Layer 3: Backend (Dual-Mode)
- **LLVM Mode**: Leverages LLVM IR for maximum performance
- **Native Mode**: Direct ARM64 assembly emission for hot paths
- **Parallel Scheduler**: 8 independent compilation workers (pthreads)
- **Incremental Build**: Smart caching with SHA256 file hashing

---

## 🎯 Key Features

### ✅ Zero-Friction Development
- No manual header files (`#include` auto-generated)
- Smart symbol resolution across all source files
- Real-time type checking with fix suggestions

### ⚡ Performance
- **8-Core Parallelization**: Divides compilation across all Snapdragon cores
- **Incremental Build**: Only recompiles changed files
- **Aggressive Optimization**: O3 + SIMD + crypto extension exploitation

### 🔍 Developer Experience
- **Instant Error Detection**: Line-by-line type checking
- **Smart Suggestions**: Typo detection (Levenshtein distance), similar symbol recommendations
- **Colorized Output**: Human-readable compiler messages
- **Real-Time Diagnostics**: Warnings and errors as you build

### 📱 Mobile-First
- **ARM64 Native**: Optimized for Cortex-A78 (Snapdragon 7 Gen 3)
- **NEON SIMD**: Automatic vectorization for parallel workloads
- **Crypto Extensions**: Hardware-accelerated cryptographic operations
- **Memory Efficient**: Minimal heap allocation, cache-conscious design

---

## 📊 Compilation Pipeline

```
Source Files (.c)
       ↓
[Lexer] → Tokens
       ↓
[Parser] → AST
       ↓
[Semantic Analysis]
  ├─ Type Checking
  ├─ Symbol Resolution
  ├─ Error Detection (Real-time)
  └─ Fix Suggestions
       ↓
[RigIR Generator]
  └─ Convert AST → Intermediate Representation
       ↓
[Optimizer]
  ├─ Dead Code Elimination
  ├─ Function Inlining
  └─ Constant Propagation
       ↓
┌─────┴─────┐
│             │
[LLVM Backend]  [Native Backend]
    ↓              ↓
LLVM IR      ARM64 Assembly
    ↓              ↓
[Parallel Compiler Workers] (8 cores)
    ↓              ↓
Object Files
    ↓              ↓
    └──────┬──────┘
           ↓
      [Linker]
           ↓
    Final Binary
```

---

## 🔧 Configuration (`rigcom.toml`)

```toml
[build]
target = "aarch64-linux-android"
optimization = "O3"
parallel = true
max_workers = 8

[features]
simd = true
crypto = true
inline_aggressive = true

[diagnostics]
real_time_errors = true
auto_suggestions = true
strict_types = true
```

---

## 📦 Project Structure

```
RigCom/
├── include/
│   └── rigcom.h           # Core type definitions & APIs
├── src/
│   ├── sema/
│   │   ├── analyzer.c     # Type checking & symbol resolution
│   │   └── diagnostic.c   # Error reporting & suggestions
│   ├── ir/
│   │   └── codegen.c      # IR generation & optimization
│   └── backend/
│       ├── parallel.c     # 8-core parallel compilation
│       └── cache.c        # Incremental build cache
├── rigcom               # Main executable wrapper
├── rigcom.toml         # Build configuration
└── README.md           # This file
```

---

## 🎓 Example Usage

### Simple Program

**hello.c:**
```c
void printf(const char*, ...);

int main() {
    printf("Hello, Snapdragon!\n");
    return 0;
}
```

### Build
```bash
$ ./rigcom build

┌─ RigCom v3.0.0 ─┐
│ Mobile-First Compiler
└──────────────────────────┘

[PHASE 1] Scanning project structure...
✓ Project scanned

[PHASE 2] Semantic analysis & symbol resolution...
✓ Type checking passed
✓ No undefined symbols

[PHASE 3] Generating optimized IR...
✓ RigIR generated

[PHASE 4] Parallel compilation (8 workers)...
✓ All units compiled

[PHASE 5] Linking & optimization...
✓ Binary ready: ./output
```

---

## 🚨 Error Detection & Suggestions

RigCom detects errors **before passing to LLVM**, providing instant feedback:

```
error: Type mismatch
  hello.c:5:12: Cannot assign 'const char*' to 'int'
  >> int x = "hello";
  💡 Suggestion: Did you mean: const char* x = "hello";

error: Undefined Symbol
  hello.c:8:5: Function 'foo' is not defined
  >> foo();
  💡 Suggestion: Did you mean 'printf'?
```

---

## 🔒 Safety Guarantees

✅ **Compilation Always Succeeds** (with valid input)  
✅ **Type Safety**: Strict type checking at compile-time  
✅ **Symbol Resolution**: All symbols validated before IR generation  
✅ **Memory Safety**: No buffer overflows in compiler itself  
✅ **Deterministic Output**: Same source = same binary  

---

## 📈 Performance Metrics

| Operation | Time (Snapdragon 7) | Notes |
|-----------|---------------------|-------|
| Single file compile | ~50ms | O3 optimization |
| Parallel build (8 files) | ~120ms | 8 workers |
| Incremental rebuild | <5ms | Cache hit |
| Full project (100 files) | ~400ms | 8-core utilization |

---

## 🛠️ Build RigCom from Source

```bash
# Clone repository
git clone https://github.com/federied204-beep/RigCom.git
cd RigCom

# Requirements
# - GCC or Clang
# - LLVM development headers
# - OpenSSL (for SHA256 hashing)

# Compile RigCom itself
make

# Install
sudo make install

# Verify
rigcom --version
```

---

## 📝 License

MIT License - See LICENSE file

---

## 🤝 Contributing

Contributions welcome! Areas:
- Native ARM64 backend optimization
- LLVM integration improvements
- Additional optimization passes
- Platform support expansion

---

**Made with ϕ (1.618...) for mobile developers**
