# x86-64 Calling Convention (System V ABI)

## Overview
The calling convention defines how functions receive arguments and return values. On macOS and Linux x86-64, we use the System V AMD64 ABI.

## Argument Passing

Arguments are passed in registers in this order:

| Argument Position | Register | Example Use |
|------------------|----------|-------------|
| 1st argument     | rdi      | strlen(str) → str in rdi |
| 2nd argument     | rsi      | strchr(str, c) → str in rdi, c in rsi |
| 3rd argument     | rdx      | memcpy(dst, src, n) → dst=rdi, src=rsi, n=rdx |
| 4th argument     | rcx      | |
| 5th argument     | r8       | |
| 6th argument     | r9       | |
| 7th+ arguments   | stack    | (rare, not needed for this project) |

## Return Values

- **Integer/pointer returns**: Use **rax** register
- **Return 0**: `xor rax, rax` then `ret`
- **Return pointer**: `mov rax, rdi` (or whatever register has the value)
- **Return -1 (error)**: `mov rax, -1` or `mov rax, 0xFFFFFFFFFFFFFFFF`

## Function Structure Template

```asm
global _my_function
section .text

_my_function:
    ; Function prologue (if needed)
    ; Save callee-saved registers if you use them
    push rbx          ; Example: saving rbx

    ; Function body
    ; Your code here
    ; Arguments available in rdi, rsi, rdx, etc.

    ; Function epilogue
    ; Restore saved registers (in reverse order)
    pop rbx

    ; Return (value should be in rax)
    ret
```

## Important Rules

1. **Stack Alignment**: The stack must be 16-byte aligned before `call` instructions
2. **Preserve registers**: If you modify callee-saved registers (rbx, r12-r15, rbp), save and restore them
3. **Return value**: Always put your return value in rax before `ret`
4. **Don't touch rsp**: Only modify the stack pointer deliberately (push/pop/add/sub)

## Examples

### strlen(const char *str)
```asm
; Input: rdi = pointer to string
; Output: rax = length

_my_strlen:
    xor rax, rax           ; rax = 0 (counter)
.loop:
    cmp byte [rdi + rax], 0  ; Compare byte at str[rax] with 0
    je .done                 ; If zero, we're done
    inc rax                  ; rax++
    jmp .loop                ; Continue loop
.done:
    ret                      ; Return (length is in rax)
```

### strchr(const char *str, int c)
```asm
; Input: rdi = pointer to string, rsi = character to find
; Output: rax = pointer to character, or 0 if not found

_my_strchr:
    ; rdi has the string pointer
    ; rsi has the character (as int, but we only care about low byte)
    ; We'll scan through string looking for the character
```

## macOS vs Linux Differences

### Function Names
- **macOS**: Functions need underscore prefix: `_my_strlen`
- **Linux**: No underscore: `my_strlen`

### System Calls
- **macOS**: Different syscall numbers and conventions
- **Linux**: Different syscall numbers

For this project, since you're on macOS (darwin), use the underscore prefix.

## Testing Your Functions

You can call your assembly functions from C:

```c
// test.c
#include <stdio.h>

extern size_t my_strlen(const char *str);

int main() {
    const char *test = "Hello, world!";
    size_t len = my_strlen(test);
    printf("Length: %zu\n", len);
    return 0;
}
```

Compile and link:
```bash
nasm -fmacho64 my_strlen.asm
gcc -o test test.c my_strlen.o
./test
```
