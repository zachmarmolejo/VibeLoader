# Makefile for OPSEC Shellcode Loader (MinGW Cross-Compile)

# Use MinGW cross-compiler for Windows targets
CC = x86_64-w64-mingw32-gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
LDFLAGS = -lntdll -lwinhttp -lcabinet
TARGET = loader.exe

SRCDIR = src
INCDIR = include
BUILDDIR = build

SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)

.PHONY: all clean debug help

all: $(BUILDDIR) $(TARGET)

debug: CFLAGS += -DDEBUG -g
debug: $(BUILDDIR) $(TARGET)

$(BUILDDIR):
	@mkdir -p $(BUILDDIR)

$(TARGET): $(OBJECTS)
	@echo "[LD] Linking $@"
	@$(CC) $(OBJECTS) -o $(BUILDDIR)/$@ $(LDFLAGS)
	@echo "[OK] Build complete: $(BUILDDIR)/$(TARGET)"

$(BUILDDIR)/%.o: $(SRCDIR)/%.c
	@echo "[CC] $<"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "Cleaning..."
	@rm -rf $(BUILDDIR)
	@echo "Clean complete"

help:
	@echo "OPSEC Shellcode Loader - Build System"
	@echo ""
	@echo "Targets:"
	@echo "  all    - Build the loader (default, silent output)"
	@echo "  debug  - Build with DEBUG output enabled"
	@echo "  clean  - Remove build artifacts"
	@echo "  help   - Show this message"
