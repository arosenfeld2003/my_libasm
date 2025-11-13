# NASM Syntax Guide

## File Structure

A NASM assembly file has three main parts:

```asm
; Declarations
global _my_function    ; Make function visible to linker
extern _printf         ; Declare external function

; Text section - your code goes here
section .text

_my_function:
    ; Function code
    ret

; Data section - initialized data
section .data
message: db "Hello", 0    ; Null-terminated string
number:  dq 42            ; 64-bit integer

; BSS section - uninitialized data
section .bss
buffer: resb 1024         ; Reserve 1024 bytes
```

## Labels

Labels mark positions in code and data:

```asm
_my_function:           ; Global label (no dot prefix)
    ; code
.loop:                  ; Local label (dot prefix)
    ; code
    jmp .loop           ; Jump to local label
    ret

.done:                  ; Another local label
    ret
```

**Local labels** (starting with `.`) are scoped to the previous global label. This means you can reuse `.loop` or `.done` in different functions.

## Comments

```asm
; Single line comment (semicolon)

mov rax, 42    ; Inline comment
```

## Declaring Functions

### macOS (Mach-O format)
```asm
global _my_strlen       ; Underscore prefix required
section .text

_my_strlen:
    ; code
    ret
```

### Linux (ELF format)
```asm
global my_strlen        ; No underscore
section .text

my_strlen:
    ; code
    ret
```

## Data Declarations

### Initialized Data (section .data)

```asm
section .data

; Define Byte (8-bit)
char_a:     db 'A'
char_zero:  db 0

; Define Word (16-bit)
port:       dw 8080

; Define Double Word (32-bit)
count:      dd 100

; Define Quad Word (64-bit)
bignum:     dq 9223372036854775807

; Strings (arrays of bytes)
message:    db "Hello, world", 0      ; Null-terminated
bytes:      db 0x48, 0x65, 0x6C, 0x6C, 0x6F  ; Array of bytes

; Multiple values
array:      dq 1, 2, 3, 4, 5

; Using $ and $$ (current position)
msg:        db "Hello"
msg_len:    equ $ - msg               ; Length of message
```

### Uninitialized Data (section .bss)

```asm
section .bss

; Reserve Byte
buffer:     resb 1024       ; Reserve 1024 bytes

; Reserve Word
ports:      resw 10         ; Reserve 10 words (20 bytes)

; Reserve Double Word
counters:   resd 5          ; Reserve 5 dwords (20 bytes)

; Reserve Quad Word
numbers:    resq 100        ; Reserve 100 qwords (800 bytes)
```

## Constants and Macros

### EQU - Define Constants
```asm
BUFFER_SIZE equ 1024
NULL        equ 0

mov rcx, BUFFER_SIZE    ; Equivalent to: mov rcx, 1024
```

### %define - Text Substitution
```asm
%define NEWLINE 10

mov al, NEWLINE         ; Equivalent to: mov al, 10
```

## Memory Addressing

### Direct Addressing
```asm
mov rax, [address]      ; Load from absolute address
mov rax, [label]        ; Load from label address
```

### Register Indirect
```asm
mov rax, [rdi]          ; Load from address in rdi
mov [rsi], rax          ; Store to address in rsi
```

### Indexed Addressing
```asm
mov rax, [rdi + 8]      ; Load from rdi + 8 offset
mov rax, [rdi + rsi]    ; Load from rdi + rsi
mov rax, [rdi + rsi*4]  ; Load from rdi + (rsi * 4)
mov rax, [rdi + rsi*8 + 16]  ; Complex addressing
```

### RIP-Relative Addressing (Position Independent Code)
```asm
lea rdi, [rel message]  ; Load address of message (relative to rip)
mov rax, [rel count]    ; Load value from count (relative to rip)
```

Use `rel` for accessing data in position-independent code (PIE), which is the default on modern systems.

## Operand Size

NASM infers sizes from operands, but sometimes you need to specify:

```asm
mov byte [rdi], 0       ; Move 1 byte
mov word [rdi], 0       ; Move 2 bytes
mov dword [rdi], 0      ; Move 4 bytes
mov qword [rdi], 0      ; Move 8 bytes

mov [rdi], byte 0       ; Alternative syntax
```

## Immediate Values

```asm
mov rax, 42             ; Decimal
mov rax, 0x2A           ; Hexadecimal
mov rax, 052            ; Octal
mov rax, 101010b        ; Binary

mov rax, -1             ; Signed (0xFFFFFFFFFFFFFFFF)
mov rax, 'A'            ; Character (0x41)
```

## Compilation

### macOS
```bash
nasm -fmacho64 myfile.asm -o myfile.o
```

### Linux
```bash
nasm -felf64 myfile.asm -o myfile.o
```

### Common Flags
- `-f`: Specify output format (macho64, elf64)
- `-o`: Specify output file
- `-g`: Include debugging information
- `-l`: Generate listing file

## Complete Example

```asm
; my_strlen.asm - Calculate string length
global _my_strlen
section .text

_my_strlen:
    ; Input: rdi = pointer to null-terminated string
    ; Output: rax = length of string

    xor rax, rax            ; rax = 0 (our counter)

.loop:
    cmp byte [rdi + rax], 0 ; Compare current byte with null
    je .done                ; If null, we're done
    inc rax                 ; Increment counter
    jmp .loop               ; Continue loop

.done:
    ret                     ; Return (length is in rax)
```

Compile and test:
```bash
nasm -fmacho64 my_strlen.asm -o my_strlen.o
# Create test.c with call to my_strlen
gcc -o test test.c my_strlen.o
./test
```

## Common Pitfalls

1. **Forgetting size specifiers:** `mov [rdi], 0` is ambiguous. Use `mov byte [rdi], 0`
2. **Wrong format:** Use `-fmacho64` on macOS, not `-felf64`
3. **Forgetting underscore:** macOS requires `_my_function`, not `my_function`
4. **Not aligning stack:** Stack must be 16-byte aligned before `call`
5. **Wrong section:** Code in `.text`, data in `.data`, uninitialized in `.bss`
