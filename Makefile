CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
DEBUGFLAGS = -g -DDEBUG
SRCDIR = src
INCDIR = include
OBJDIR = obj
EXAMPLEDIR = examples
TESTDIR = tests

TARGET = knapsack_solver
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
HEADERS = $(wildcard $(INCDIR)/*.h)

.PHONY: all clean debug test examples install uninstall help

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ -lm

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(HEADERS) | $(OBJDIR)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

debug: CFLAGS += $(DEBUGFLAGS)
debug: clean $(TARGET)

clean:
	rm -rf $(OBJDIR)
	rm -f $(TARGET)
	rm -f $(EXAMPLEDIR)/*.exe
	rm -f $(TESTDIR)/*.exe
	rm -f *.exe

test: $(TARGET)
	@echo "Building and running tests..."
	@if [ -d "$(TESTDIR)" ]; then \
		for test_file in $(TESTDIR)/*.c; do \
			if [ -f "$$test_file" ]; then \
				test_name=$$(basename "$$test_file" .c); \
				echo "Building test: $$test_name"; \
				$(CC) $(CFLAGS) -I$(INCDIR) $(filter-out $(OBJDIR)/main.o, $(OBJECTS)) "$$test_file" -o $(TESTDIR)/"$$test_name".exe -lm; \
				echo "Running test: $$test_name"; \
				$(TESTDIR)/"$$test_name".exe; \
			fi; \
		done; \
	else \
		echo "No test directory found."; \
	fi

examples: $(TARGET)
	@echo "Building examples..."
	@if [ -d "$(EXAMPLEDIR)" ]; then \
		for example_file in $(EXAMPLEDIR)/*.c; do \
			if [ -f "$$example_file" ]; then \
				example_name=$$(basename "$$example_file" .c); \
				echo "Building example: $$example_name"; \
				$(CC) $(CFLAGS) -I$(INCDIR) $(filter-out $(OBJDIR)/main.o, $(OBJECTS)) "$$example_file" -o $(EXAMPLEDIR)/"$$example_name".exe -lm; \
			fi; \
		done; \
	else \
		echo "No examples directory found."; \
	fi

run: $(TARGET)
	./$(TARGET)

install: $(TARGET)
	@echo "Installing $(TARGET)..."
	cp $(TARGET) /usr/local/bin/
	cp -r $(INCDIR)/* /usr/local/include/
	@echo "Installation completed."

uninstall:
	@echo "Uninstalling $(TARGET)..."
	rm -f /usr/local/bin/$(TARGET)
	rm -f /usr/local/include/knapsack.h
	@echo "Uninstallation completed."

help:
	@echo "Available targets:"
	@echo "  all       - Build the main program (default)"
	@echo "  debug     - Build with debug symbols and flags"
	@echo "  clean     - Remove all build files"
	@echo "  test      - Build and run tests"
	@echo "  examples  - Build example programs"
	@echo "  run       - Build and run the main program"
	@echo "  install   - Install the program system-wide"
	@echo "  uninstall - Remove installed files"
	@echo "  help      - Show this help message"
	@echo ""
	@echo "Compiler flags:"
	@echo "  CFLAGS = $(CFLAGS)"
	@echo "  Add DEBUG=1 to enable debug build"

valgrind: debug
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

lint:
	@echo "Running static analysis..."
	@if command -v cppcheck >/dev/null 2>&1; then \
		cppcheck --enable=all --std=c11 -I$(INCDIR) $(SRCDIR)/*.c; \
	else \
		echo "cppcheck not found. Install it for static analysis."; \
	fi

format:
	@echo "Formatting code..."
	@if command -v astyle >/dev/null 2>&1; then \
		astyle --style=linux --indent=spaces=4 --convert-tabs $(SRCDIR)/*.c $(INCDIR)/*.h; \
	else \
		echo "astyle not found. Install it for code formatting."; \
	fi

analyze: lint
	@echo "Code analysis completed."

package: clean
	@echo "Creating package..."
	tar -czf knapsack-solver.tar.gz --exclude='*.tar.gz' --exclude='.git' .
	@echo "Package created: knapsack-solver.tar.gz"