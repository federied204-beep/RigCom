# RigCom v3.0 Makefile
# Multi-platform C Compiler

CC := clang
CFLAGS := -Wall -Wextra -O2 -std=c99 -I./include
LDFLAGS := -lpthread -lssl -lcrypto

SOURCES := \
    src/sema/analyzer.c \
    src/sema/diagnostic.c \
    src/ir/codegen.c \
    src/backend/parallel.c \
    src/build/cache.c \
    src/parser/lexer.c \
    src/parser/parser.c \
    src/cross/platform.c \
    src/web/editor.c \
    src/main.c

OBJECTS := $(SOURCES:.c=.o)
TARGET := rigcom

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@echo "[LINK] Building $(TARGET)..."
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "[✓] Compiler ready: ./$(TARGET)"

%.o: %.c
	@echo "[CC] Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "[CLEAN] Removing build artifacts..."
	@rm -f $(OBJECTS) $(TARGET) .rigcom_build/*.o .rigcom_build/*.s

install: $(TARGET)
	@echo "[INSTALL] Installing to /usr/local/bin..."
	@sudo cp $(TARGET) /usr/local/bin/
	@sudo chmod +x /usr/local/bin/$(TARGET)
	@echo "[✓] Installation complete"

uninstall:
	@echo "[UNINSTALL] Removing from /usr/local/bin..."
	@sudo rm -f /usr/local/bin/$(TARGET)

test:
	@echo "[TEST] Running test suite..."
	@./$(TARGET) check examples/hello.c

.PHONY: all clean install uninstall test
