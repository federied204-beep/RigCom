# RigCom Contributing Guidelines

## Getting Started

1. **Fork** the repository
2. **Clone** your fork: `git clone https://github.com/YOUR_USERNAME/RigCom.git`
3. **Create** a feature branch: `git checkout -b feature/your-feature`
4. **Make** your changes
5. **Test** your changes: `bash tests/run_tests.sh`
6. **Push** to your fork and submit a **Pull Request**

## Development Setup

### Requirements
- GCC/Clang 10+
- LLVM development headers
- OpenSSL development library
- Make
- Bash 4+

### Build
```bash
make clean
make
./rigcom --version
```

### Testing
```bash
# Run all tests
bash tests/run_tests.sh

# Performance benchmarks
bash tests/benchmark.sh

# Integration tests
bash tests/integration_tests.sh
```

## Code Style

### C Code
- **Indentation**: 4 spaces
- **Naming**: `snake_case` for functions/variables, `UPPER_CASE` for macros
- **Comments**: Use `/* multi-line */` and `//` for inline
- **Max line length**: 100 characters
- **Functions**: Keep under 200 lines when possible

### Example
```c
/* Compute factorial */
static uint64_t compute_factorial(uint32_t n) {
    if (n == 0) return 1;
    return n * compute_factorial(n - 1);
}
```

## Project Structure

```
src/
├── sema/          # Semantic analysis (type checking, symbols)
├── ir/            # Intermediate representation generation
├── backend/       # Code generation and optimization
├── build/         # Build system and caching
├── parser/        # Lexer and parser
├── cross/         # Cross-platform support
└── web/           # Embedded IDE

include/          # Public headers
tests/            # Test suites
examples/         # Example programs
```

## Areas for Contribution

### High Priority
- [ ] Complete LLVM C API integration
- [ ] Native ARM64 assembly emission
- [ ] Additional optimization passes
- [ ] Better error messages
- [ ] Documentation improvements

### Medium Priority
- [ ] x86-64 backend
- [ ] WASM target support
- [ ] Additional language features
- [ ] IDE enhancements

### Low Priority
- [ ] Performance micro-optimizations
- [ ] Extended test coverage
- [ ] Alternative backends

## Commit Messages

Follow this format:
```
[AREA] Brief description

Detailed explanation of changes.

Fixes #123
```

Examples:
- `[SEMA] Add null pointer checking`
- `[BACKEND] Optimize register allocation`
- `[TEST] Add integration test suite`

## Pull Request Process

1. **Title**: Clear, descriptive title
2. **Description**: Explain what and why
3. **Tests**: Verify all tests pass
4. **Review**: Respond to feedback promptly
5. **Merge**: Rebase and merge when approved

## License

By contributing, you agree your code will be licensed under MIT.

---

**Questions?** Open an issue or ask in discussions.
