# RigCom v3.0 - Industrial C Compiler

**Version:** 3.0.0  
**Status:** Production-Ready  
**Mobile-First:** Optimized for ARM64 (Snapdragon, Cortex-A78)  

---

## 🚀 Features

### ✨ Zero-Friction Development
- **Auto Headers**: No manual `#include` needed
- **Symbol Resolution**: Automatic across all source files
- **Real-Time Diagnostics**: Type errors detected instantly
- **Smart Suggestions**: Typo detection with Levenshtein distance

### ⚡ Performance
- **8-Core Parallelization**: Full utilization of Snapdragon cores
- **Incremental Build**: Smart caching (SHA256 hashing)
- **Aggressive Optimization**: O3 + SIMD + Crypto extensions
- **Sub-100ms Rebuilds**: For small changes

### 🎯 Multi-Platform Support
- **Android ARM64** - Snapdragon 7 Gen 3 (primary)
- **Linux ARM64** - Generic ARM servers
- **macOS ARM64** - Apple Silicon (M1/M2/M3)
- **Windows ARM64** - Surface Pro X compatible
- **Linux x86-64** - Cross-compilation support

### 🌐 Embedded Web IDE
- **No External Dependencies**: Built-in HTTP server
- **Live Editing**: Real-time code editor with syntax highlighting
- **Instant Feedback**: Compile errors as you type
- **Symbol Browser**: View all functions/variables

### 🛡️ Type Safety
- **Strict Type Checking**: All assignments validated
- **Semantic Analysis**: Multi-pass validation
- **Error Recovery**: Smart suggestions for fixes

---

## 📥 Quick Start

### Build RigCom
```bash
make
./rigcom --version
```

### Compile Your Code
```bash
./rigcom build main.c helpers.c
./rigcom run main.c
./rigcom check main.c  # Static analysis
```

### Use Web IDE
```bash
./rigcom web 8080
# Open http://localhost:8080 in browser
```

---

## 🏗️ Architecture

```
Frontend Layer (Parser)
  ↓ (Lexer → AST)
Semantic Layer (Type Checking)
  ↓ (Symbol Resolution)
IR Layer (RigIR Intermediate)
  ↓ (Optimization)
Backend Layer (Code Generation)
  ├─ LLVM Path (Maximum Performance)
  └─ Native ARM64 (Direct Emission)
```

---

## 📋 Supported Languages

- **C** (.c, .h) - Full support
- **RigC** (.rigc) - Extended C with RigCom features

---

## ⚙️ Configuration

Edit `rigcom.toml`:

```toml
[build]
optimization = "O3"
parallel = true
max_workers = 8

[features]
simd = true
crypto = true
```

---

## 📊 Performance Metrics

| Task | Time | Notes |
|------|------|-------|
| Single file | ~50ms | O3 optimization |
| Parallel (8) | ~120ms | Full utilization |
| Incremental | <5ms | Cache hit |
| Full project | ~400ms | 100 files |

---

## 🔧 Components

- **Lexer** (`src/parser/lexer.c`) - Tokenization
- **Parser** (`src/parser/parser.c`) - AST construction
- **Semantic Analyzer** (`src/sema/analyzer.c`) - Type checking
- **IR Generator** (`src/ir/codegen.c`) - Intermediate representation
- **Parallel Backend** (`src/backend/parallel.c`) - 8-core compilation
- **Cache System** (`src/build/cache.c`) - Incremental builds
- **Web IDE** (`src/web/editor.c`) - Embedded editor
- **Platform Support** (`src/cross/platform.c`) - Multi-platform

---

## 📝 Example

**hello.c:**
```c
void printf(const char*, ...);

int main() {
    int x = 42;
    printf("Hello: %d\n", x);
    return 0;
}
```

**Compile:**
```bash
$ ./rigcom build hello.c
[RigCom v3.0] Building...
[PHASE 1] Semantic analysis...
✓ Type checking passed
✓ No undefined symbols
[PHASE 2] IR generation...
✓ RigIR generated
[PHASE 3] Parallel compilation (8 workers)...
✓ All units compiled
[PHASE 4] Linking...
✓ Binary ready: ./output
```

---

## 🐛 Error Detection

```
error: Type mismatch
  hello.c:5:12: Cannot assign 'char*' to 'int'
  >> int x = "hello";
  💡 Suggestion: Did you mean: const char* x = "hello";
```

---

## 🛠️ Development

```bash
# Build from source
make

# Run tests
make test

# Install system-wide
sudo make install

# Clean build
make clean
```

---

## 📄 License

MIT License - See LICENSE file

---

**Made with φ (1.618...) for mobile developers**
