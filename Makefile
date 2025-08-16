# Makefile for Virtual Memory Simulator

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lmicrohttpd -lcjson -lm
TARGET = vm_simulator
SRCDIR = src
BUILDDIR = build
ALGORITHMDIR = $(SRCDIR)/algorithms
UTILSDIR = $(SRCDIR)/utils

# Source files
MAIN_SRC = $(SRCDIR)/main.c
CORE_SRC = $(SRCDIR)/vm_simulator.c
ALGO_SRC = $(ALGORITHMDIR)/fifo.c $(ALGORITHMDIR)/lru.c $(ALGORITHMDIR)/optimal.c

# All source files
SOURCES = $(MAIN_SRC) $(CORE_SRC) $(ALGO_SRC)

# Object files (in build directory)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)

# Default target
all: $(TARGET)

# Create build directory
$(BUILDDIR):
	mkdir -p $(BUILDDIR)
	mkdir -p $(BUILDDIR)/algorithms
	mkdir -p $(BUILDDIR)/utils

# Main target
$(TARGET): $(BUILDDIR) $(OBJECTS)
	$(CC) $(OBJECTS) -o $(BUILDDIR)/$(TARGET)
	@echo "Build complete! Executable: $(BUILDDIR)/$(TARGET)"

# Compile main.c
$(BUILDDIR)/main.o: $(SRCDIR)/main.c $(SRCDIR)/vm_simulator.h
	$(CC) $(CFLAGS) -c $< -o $@

# Compile vm_simulator.c
$(BUILDDIR)/vm_simulator.o: $(SRCDIR)/vm_simulator.c $(SRCDIR)/vm_simulator.h
	$(CC) $(CFLAGS) -c $< -o $@

# Compile algorithm files
$(BUILDDIR)/algorithms/%.o: $(ALGORITHMDIR)/%.c $(SRCDIR)/vm_simulator.h
	$(CC) $(CFLAGS) -c $< -o $@

# Compile utility files (if any)
$(BUILDDIR)/utils/%.o: $(UTILSDIR)/%.c $(SRCDIR)/vm_simulator.h
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf $(BUILDDIR)
	@echo "Clean complete!"

# Install (copy to system path) - optional
install: $(TARGET)
	cp $(BUILDDIR)/$(TARGET) /usr/local/bin/$(TARGET)
	@echo "Installed to /usr/local/bin/$(TARGET)"

# Run the program
run: $(TARGET)
	./$(BUILDDIR)/$(TARGET)

# Create sample test files
test-files:
	mkdir -p data/test_sequences
	echo "1 2 3 4 1 2 5 1 2 3 4 5" > data/test_sequences/sequence1.txt
	echo "7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1" > data/test_sequences/sequence2.txt
	echo "0 1 2 3 0 1 4 0 1 2 3 4" > data/test_sequences/sequence3.txt
	@echo "Sample test files created in data/test_sequences/"

# Debug build with extra debugging info
debug: CFLAGS += -DDEBUG -g3
debug: $(TARGET)

# Release build with optimizations
release: CFLAGS += -O3 -DNDEBUG
release: clean $(TARGET)

# Check for memory leaks (requires valgrind)
memcheck: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(BUILDDIR)/$(TARGET)

# Display help
help:
	@echo "Available targets:"
	@echo "  all          - Build the project (default)"
	@echo "  clean        - Remove build files"
	@echo "  run          - Build and run the program"
	@echo "  debug        - Build with debug information"
	@echo "  release      - Build optimized release version"
	@echo "  test-files   - Create sample test input files"
	@echo "  memcheck     - Run with valgrind memory checker"
	@echo "  install      - Install to system PATH"
	@echo "  help         - Show this help message"

# Mark these as phony targets (not files)
.PHONY: all clean run debug release test-files memcheck install help


# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lmicrohttpd -lcjson -lm

# Directories
SRCDIR = src
BUILDDIR = build
APIDIR = $(SRCDIR)/api
ALGDIR = $(SRCDIR)/algorithms

# Source files
CLI_SOURCES = $(SRCDIR)/main.c $(SRCDIR)/vm_simulator.c $(ALGDIR)/fifo.c $(ALGDIR)/lru.c $(ALGDIR)/optimal.c
API_SOURCES = $(SRCDIR)/vm_simulator.c $(ALGDIR)/fifo.c $(ALGDIR)/lru.c $(ALGDIR)/optimal.c \
              $(APIDIR)/server.c $(APIDIR)/handlers.c $(APIDIR)/json_utils.c

# Targets
CLI_TARGET = $(BUILDDIR)/vm_simulator
API_TARGET = $(BUILDDIR)/vm_api_server

# Default target
all: cli api

# CLI version (original)
cli: $(CLI_TARGET)

$(CLI_TARGET): $(CLI_SOURCES)
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -o $@ $^ -lm

# API server version
api: $(API_TARGET)

$(API_TARGET): $(API_SOURCES) $(APIDIR)/api_main.c
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Install dependencies (Ubuntu/Debian)
deps:
	sudo apt-get update
	sudo apt-get install -y libmicrohttpd-dev libcjson-dev

# Create web directory and files
web-files:
	@mkdir -p $(SRCDIR)/web
	@echo "Creating basic web files..."

# Run CLI version
run-cli: cli
	./$(CLI_TARGET)

# Run API server
run-api: api
	./$(API_TARGET)

# Test API endpoints
test-api: api
	@echo "Starting API server in background..."
	./$(API_TARGET) &
	@sleep 2
	@echo "Testing API endpoints..."
	chmod +x api_test.sh
	./api_test.sh
	@pkill vm_api_server || true

# Clean build files
clean:
	rm -rf $(BUILDDIR)

# Development build with debug symbols
debug: CFLAGS += -DDEBUG -g3
debug: all

# Release build with optimizations
release: CFLAGS += -O3 -DNDEBUG
release: all

.PHONY: all cli api deps web-files run-cli run-api test-api clean debug release