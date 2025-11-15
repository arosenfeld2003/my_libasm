# Assembly Learning Documentation

Welcome to your x86-64 assembly reference guide! Read these in order to build your understanding.

## Documentation Index

1. **[Registers](01-registers.md)** - Understanding CPU registers
   - General purpose registers (rax, rbx, rcx, etc.)
   - Register sizes (64/32/16/8 bit)
   - Caller-saved vs callee-saved registers

2. **[Calling Convention](02-calling-convention.md)** - How functions work
   - Argument passing (rdi, rsi, rdx, rcx, r8, r9)
   - Return values (rax)
   - Function structure and stack alignment
   - macOS vs Linux differences

3. **[Instructions](03-instructions.md)** - Common assembly operations
   - Data movement (mov, lea)
   - Arithmetic (add, sub, inc, dec)
   - Logic operations (and, or, xor)
   - Comparisons and jumps (cmp, jmp, je, jne)
   - String operations (rep stosb, movsb)

4. **[NASM Syntax](04-nasm-syntax.md)** - Writing NASM assembly
   - File structure (sections, labels)
   - Data declarations
   - Memory addressing modes
   - Compilation commands

5. **[System Calls](05-syscalls.md)** - Making system calls on macOS
   - macOS syscall numbering (0x2000000 offset)
   - Calling convention for syscalls
   - Error handling
   - Official sources and verification

6. **[Thinking in Assembly](06-thinking-in-assembly.md)** - The cognitive journey
   - The abstraction ladder (JS → C → Assembly)
   - What are registers, really?
   - Mental models and metaphors
   - Step-by-step: writing strlen from scratch
   - Common mental traps and how to avoid them
   - The gap between reading and writing assembly

## Function Implementation Guide

Suggested order from simplest to most complex:

### Phase 1: Foundation (Start Here)
**my_strlen** - Perfect first function
- Single argument (rdi = string pointer)
- Simple loop with counter
- No memory modification
- Return integer in rax
- *Concepts: basic loop, byte access, null terminator check*

**my_strchr** - Adds conditional logic
- Two arguments (rdi = string, rsi = character to find)
- Loop with character comparison
- Return pointer (or NULL)
- *Concepts: pointer return, conditional jumps, finding vs counting*

### Phase 2: Memory Operations
**my_memset** - Fill memory with a value
- Three arguments (rdi = destination, rsi = byte value, rdx = count)
- Writing to memory
- Can use `rep stosb` instruction
- *Concepts: memory writing, byte operations, rep prefix*

**my_memcpy** - Copy memory regions
- Three arguments (rdi = dest, rsi = source, rdx = count)
- Reading and writing
- Can use `rep movsb` instruction
- *Concepts: source/destination, memory copying, rep prefix*

### Phase 3: String Comparisons
**my_strcmp** - Compare two strings
- Two arguments (rdi = str1, rsi = str2)
- Loop comparing bytes
- Return negative/zero/positive
- *Concepts: dual loop, signed comparison, return conventions*

**my_strncmp** - Limited comparison
- Three arguments (rdi = str1, rsi = str2, rdx = n)
- Like strcmp but with max length
- *Concepts: counter limits, early exit conditions*

**my_strcasecmp** - Case-insensitive comparison
- Two arguments (rdi = str1, rsi = str2)
- Character conversion (toupper/tolower logic)
- *Concepts: character manipulation, ASCII values*

### Phase 4: Advanced Operations
**my_memmove** - Copy with overlap handling
- Three arguments (rdi = dest, rsi = source, rdx = count)
- Like memcpy but handles overlapping regions
- Must choose copy direction
- *Concepts: overlap detection, reverse iteration*

**my_index** - Find character in string
- Two arguments (rdi = string, rsi = character)
- Similar to strchr (may be identical)
- *Concepts: review of strchr*

### Phase 5: System Calls
**my_write** - Write to file descriptor
- Three arguments (rdi = fd, rsi = buffer, rdx = count)
- System call invocation
- Error handling
- *Concepts: syscall instruction, return values, errno*

**my_read** - Read from file descriptor
- Three arguments (rdi = fd, rsi = buffer, rdx = count)
- System call invocation
- Error handling
- *Concepts: syscall instruction, return values, errno*

## Quick Start Example

Here's `my_strlen` to show the basic pattern:

```asm
global _my_strlen
section .text

_my_strlen:
    ; Input: rdi = pointer to null-terminated string
    ; Output: rax = length of string

    xor rax, rax                ; counter = 0

.loop:
    cmp byte [rdi + rax], 0     ; if string[counter] == '\0'
    je .done                     ; goto done
    inc rax                      ; counter++
    jmp .loop                    ; repeat

.done:
    ret                          ; return counter (in rax)
```

### Testing Your Code

1. Write the assembly function
2. Create a C test file
3. Compile both and link together
4. Run and verify

```bash
nasm -fmacho64 my_strlen.asm -o my_strlen.o
gcc -o test test_strlen.c my_strlen.o
./test
```

## Key Concepts by Function

| Function | Key Learning Points |
|----------|-------------------|
| my_strlen | Basic loop, byte access, counting |
| my_strchr | Pointer returns, character comparison |
| my_memset | Memory writing, rep instruction |
| my_memcpy | Memory copying, source/dest pointers |
| my_strcmp | String comparison, return value conventions |
| my_strncmp | Bounded loops, multiple exit conditions |
| my_strcasecmp | Character manipulation, case handling |
| my_memmove | Overlap detection, bidirectional copy |
| my_index | Reinforcement of strchr concepts |
| my_write | System calls, file descriptors |
| my_read | System calls, buffer handling |

## Tips for Success

1. **Start simple** - Don't try to optimize on your first attempt
2. **Test frequently** - Write a test for each function as you go
3. **Use comments** - Document your thinking in the assembly code
4. **Refer back** - These docs are here for reference as you code
5. **One function at a time** - Master each before moving to the next
6. **Compare with real functions** - Test your output against libc versions
7. **Read the man pages** - `man strlen`, `man strchr`, etc. to understand exact behavior

## Understanding What Each Function Does

Before implementing, understand the C library behavior:

```bash
man strlen      # Read the manual page
man strchr      # Understand return values and edge cases
man memcpy      # Note: undefined behavior on overlap
man memmove     # Handles overlap correctly
```

## Resources

- [Intel x86-64 Manual](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html)
- [NASM Documentation](https://www.nasm.us/doc/)
- [System V ABI](https://wiki.osdev.org/System_V_ABI)
- Man pages for each function to understand expected behavior
