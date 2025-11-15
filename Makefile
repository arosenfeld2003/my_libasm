# Library name
NAME = libasm.a

# Directories
SRC_DIR = src
TEST_DIR = tests
BUILD_DIR = build
DOCS_DIR = docs

# Assembler and compiler
NASM = nasm
CC = gcc

# Detect OS for proper flags
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    # macOS - compile for x86_64 (works on both Intel and Apple Silicon via Rosetta)
    NASM_FLAGS = -f macho64
    NASM_DEFINES = -D__MACOS__
    ARCH_FLAGS = -arch x86_64
else ifeq ($(UNAME_S),Linux)
    # Linux
    NASM_FLAGS = -f elf64
    NASM_DEFINES = -D__LINUX__
    ARCH_FLAGS =
else
    $(error Unsupported operating system: $(UNAME_S))
endif

# Additional flags
NASM_FLAGS += -g $(NASM_DEFINES)
CFLAGS = -Wall -Wextra -Werror -I. $(ARCH_FLAGS)
LDFLAGS = -L. -lasm $(ARCH_FLAGS)

# Assembly source files (automatically discover all .asm files in src/)
ASM_SRCS = $(wildcard $(SRC_DIR)/*.asm)

# Object files
ASM_OBJS = $(patsubst $(SRC_DIR)/%.asm,$(BUILD_DIR)/%.o,$(ASM_SRCS))

# Test files
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
TEST_EXEC = test_libasm

# Colors for pretty output
GREEN = \033[0;32m
BLUE = \033[0;34m
RED = \033[0;31m
RESET = \033[0m

# Targets
.PHONY: all clean fclean re test help directories

all: directories $(NAME)
	@echo "$(GREEN)✓ Library $(NAME) built successfully$(RESET)"

# Create necessary directories
directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(SRC_DIR)
	@mkdir -p $(TEST_DIR)

# Build the static library
$(NAME): $(ASM_OBJS)
	@echo "$(BLUE)Creating static library $(NAME)...$(RESET)"
	@ar rcs $(NAME) $(ASM_OBJS)
	@ranlib $(NAME)

# Compile assembly files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	@echo "$(BLUE)Assembling $<...$(RESET)"
	@$(NASM) $(NASM_FLAGS) $< -o $@

# Build and run tests
test: all
	@if [ -f "$(TEST_DIR)/main.c" ]; then \
		echo "$(BLUE)Compiling tests...$(RESET)"; \
		$(CC) $(CFLAGS) $(TEST_DIR)/*.c $(LDFLAGS) -o $(TEST_EXEC); \
		echo "$(GREEN)Running tests...$(RESET)"; \
		./$(TEST_EXEC); \
	else \
		echo "$(RED)No test files found in $(TEST_DIR)/$(RESET)"; \
	fi

# Clean object files
clean:
	@echo "$(RED)Cleaning object files...$(RESET)"
	@rm -rf $(BUILD_DIR)

# Clean everything
fclean: clean
	@echo "$(RED)Cleaning library and executables...$(RESET)"
	@rm -f $(NAME)
	@rm -f $(TEST_EXEC)

# Rebuild everything
re: fclean all

# Help target
help:
	@echo "$(BLUE)Available targets:$(RESET)"
	@echo "  $(GREEN)all$(RESET)        - Build the library (default)"
	@echo "  $(GREEN)test$(RESET)       - Build and run tests"
	@echo "  $(GREEN)clean$(RESET)      - Remove object files"
	@echo "  $(GREEN)fclean$(RESET)     - Remove all generated files"
	@echo "  $(GREEN)re$(RESET)         - Rebuild everything from scratch"
	@echo "  $(GREEN)help$(RESET)       - Show this help message"
	@echo ""
	@echo "$(BLUE)Project structure:$(RESET)"
	@echo "  $(SRC_DIR)/     - Assembly source files (.asm)"
	@echo "  $(TEST_DIR)/    - Test files (.c)"
	@echo "  $(BUILD_DIR)/   - Compiled object files (.o)"
	@echo "  $(DOCS_DIR)/    - Documentation"
