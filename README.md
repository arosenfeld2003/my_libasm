# Welcome to My Libasm
***

A complete implementation of common C standard library functions in x86-64 assembly (NASM syntax) for macOS and Linux. This project demonstrates low-level programming concepts including register management, calling conventions, memory operations, and system calls.

## Task

The challenge is to implement 11 essential C standard library functions entirely in x86-64 assembly language, matching the exact behavior and interface of their libc counterparts. This requires understanding:

- **CPU registers and their hierarchies** (rax/eax/ax/al)
- **System V AMD64 calling convention** (argument passing, return values, caller/callee-saved registers)
- **Memory addressing modes** and pointer arithmetic at the byte level
- **String and memory operations** with proper null-termination and boundary handling
- **System calls** with platform-specific conventions (macOS BSD-style syscalls)
- **Edge cases** like overlapping memory regions, case-insensitive comparisons, and error handling

The real challenge isn't just making the functions work—it's understanding how high-level abstractions (strings, arrays, functions) map to low-level machine operations (registers, memory addresses, instruction sequences).

## Description

This project implements 11 functions organized by complexity:

### Phase 1: Foundation
- **my_strlen** - Count string length (basic loop with byte access)
- **my_strchr** - Find first occurrence of character (pointer return, conditional logic)

### Phase 2: Memory Operations
- **my_memset** - Fill memory with byte value (uses `rep stosb` instruction)
- **my_memcpy** - Copy memory regions (uses `rep movsb` instruction)

### Phase 3: String Comparisons
- **my_strcmp** - Compare two strings (signed byte comparison)
- **my_strncmp** - Compare strings up to n bytes (bounded comparison)
- **my_strcasecmp** - Case-insensitive string comparison (character conversion)

### Phase 4: Advanced Operations
- **my_memmove** - Copy with overlap handling (bidirectional copy with direction flag)
- **my_index** - Find character in string (BSD variant of strchr)

### Phase 5: System Calls
- **my_write** - Write to file descriptor (syscall 0x2000004 on macOS)
- **my_read** - Read from file descriptor (syscall 0x2000003 on macOS)

### Development Methodology

The project follows **Test-Driven Development (TDD)**:
1. Write comprehensive C test suite for each function
2. Compile and run tests (RED - see failures)
3. Implement assembly function
4. Run tests again (GREEN - all passing)
5. Refactor if needed

Final result: **123 tests passing** across all 11 functions.

### Technical Highlights

**Register Preservation**: Functions preserve caller-saved registers and return values correctly
```asm
push rdi              ; Save pointer
; ... modify registers ...
pop rax               ; Restore as return value
```

**Zero Extension**: Using 32-bit registers for shorter instruction encoding
```asm
movzx eax, byte [rdi]  ; Loads byte, auto zero-extends to rax
```

**Overlap Detection**: Smart memory copying in memmove
```asm
cmp rdi, rsi          ; Compare dest and src
jb .forward           ; If dest < src, copy forward
; Check if dest < src + count (overlap check)
mov rax, rsi
add rax, rdx
cmp rdi, rax
jae .forward          ; No overlap, copy forward
; Otherwise copy backward
```

**Error Handling**: macOS syscalls use carry flag for errors
```asm
mov rax, 0x2000004    ; write syscall
syscall
jc .error             ; Jump if carry flag set
ret
.error:
mov rax, -1
ret
```

## Installation

### Prerequisites
- **NASM** (Netwide Assembler) - `brew install nasm` on macOS or `apt-get install nasm` on Linux
- **GCC** - For linking and compiling test suite
- **Make** - Build automation (optional, for using Makefile)

### How to Compile Assembly with NASM

Example assembly file using one of our functions:

```bash
$> cat example.asm
```
```asm
global    _main
extern    _my_strlen

section   .text
_main:
    push      rbx                    ; Align stack
    lea       rdi, [rel message]     ; First argument: pointer to string
    call      _my_strlen             ; Call our assembly function
    pop       rbx                    ; Restore stack
    ret

section   .data
message:  db        "Hello, world", 0
```

How to compile:

```bash
# macOS
$> nasm -fmacho64 example.asm
$> nasm -fmacho64 src/my_strlen.asm

# Linux
$> nasm -felf64 example.asm
$> nasm -felf64 src/my_strlen.asm

# Link with gcc
$> gcc example.o my_strlen.o -o example
$> ./example
```

### Build the Complete Library

```bash
make
```

This will:
1. Assemble all `.asm` files in `src/` to object files in `build/`
2. Link them into `libasm.a` static library
3. Compile the test suite and link with the library
4. Run all 123 tests

### Build Commands

```bash
make          # Build library and run tests
make clean    # Remove build artifacts
make re       # Clean rebuild
make test     # Run test suite only
```

The Makefile automatically:
- Detects macOS vs Linux for platform-specific flags (`-fmacho64` vs `-felf64`)
- Discovers all `.asm` files in `src/`
- Compiles for x86_64 architecture (including Apple Silicon Macs)
- Links all object files into a static library

## Usage

### As a Library

Include the header and link against `libasm.a`:

```c
#include "libasm.h"

int main(void) {
    const char *str = "Hello, Assembly!";
    size_t len = my_strlen(str);           // Returns 16

    char *found = my_strchr(str, 'A');     // Returns pointer to 'A'

    char buffer[20];
    my_memset(buffer, 0, sizeof(buffer));  // Zero out buffer
    my_memcpy(buffer, str, len);           // Copy string

    int cmp = my_strcmp(str, "Hello");     // Returns positive value

    ssize_t n = my_write(1, str, len);     // Write to stdout

    return 0;
}
```

Compile with:
```bash
gcc -o myprogram main.c libasm.a
```

### Running Tests

```bash
./test_libasm
```

Output:
```
=== Running libasm Test Suite ===

Testing my_strlen...
  PASS: Empty string
  PASS: Single character
  PASS: Normal string
  ...
PASS: my_strlen

Testing my_strchr...
  PASS: Find first character
  PASS: Find middle character
  ...
PASS: my_strchr

...

=== Test Results ===
Passed:  11
Failed:  0
Skipped: 0
Total:   11

All tests passed!
```

### Project Structure

```
my_libasm/
├── Makefile              # Build automation
├── libasm.h              # Function prototypes
├── src/                  # Assembly implementations
│   ├── my_strlen.asm
│   ├── my_strchr.asm
│   ├── my_memset.asm
│   ├── my_memcpy.asm
│   ├── my_strcmp.asm
│   ├── my_strncmp.asm
│   ├── my_strcasecmp.asm
│   ├── my_memmove.asm
│   ├── my_index.asm
│   ├── my_write.asm
│   └── my_read.asm
├── tests/                # Test suite
│   ├── main.c           # Test runner
│   └── test_*.c         # Individual function tests
└── docs/                # Learning documentation
    ├── 00-index.md      # Overview and roadmap
    ├── 01-registers.md  # CPU registers guide
    ├── 02-calling-convention.md
    ├── 03-instructions.md
    ├── 04-nasm-syntax.md
    ├── 05-syscalls.md   # macOS syscall details
    └── 06-thinking-in-assembly.md  # Learning journey
```

### Documentation

Comprehensive learning documentation is available in the `docs/` directory:

- **[00-index.md](docs/00-index.md)** - Start here! Project overview and function implementation order
- **[01-registers.md](docs/01-registers.md)** - Understanding CPU registers
- **[02-calling-convention.md](docs/02-calling-convention.md)** - How function arguments work
- **[03-instructions.md](docs/03-instructions.md)** - Common assembly instructions
- **[04-nasm-syntax.md](docs/04-nasm-syntax.md)** - NASM-specific syntax
- **[05-syscalls.md](docs/05-syscalls.md)** - System calls on macOS
- **[06-thinking-in-assembly.md](docs/06-thinking-in-assembly.md)** - The cognitive journey from high-level to low-level thinking

### Platform Support

- **macOS** (tested on Apple Silicon with x86_64 emulation)
- **Linux** (x86-64)

The Makefile automatically detects the platform and applies appropriate flags.

### The Core Team


<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
