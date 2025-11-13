# x86-64 Registers

## What are Registers?
Registers are small, fast storage locations inside the CPU. Think of them as variables that are built into the processor itself. In x86-64 assembly, registers are your primary way of working with data.

## General Purpose Registers

| 64-bit | 32-bit | 16-bit | 8-bit | Purpose |
|--------|--------|--------|-------|---------|
| rax    | eax    | ax     | al    | Accumulator - **return values go here** |
| rbx    | ebx    | bx     | bl    | Base register |
| rcx    | ecx    | cx     | cl    | Counter (used in loops) |
| rdx    | edx    | dx     | dl    | Data register |
| rsi    | esi    | si     | sil   | Source index (string/memory operations) |
| rdi    | edi    | di     | dil   | Destination index |
| rbp    | ebp    | bp     | bpl   | Base pointer (stack frame) |
| rsp    | esp    | sp     | spl   | Stack pointer |
| r8-r15 |        |        |       | Additional general purpose registers |

## Register Sizes
Registers can be accessed at different sizes:
- **64-bit**: rax, rbx, rcx, etc. (full register)
- **32-bit**: eax, ebx, ecx, etc. (lower 32 bits)
- **16-bit**: ax, bx, cx, etc. (lower 16 bits)
- **8-bit**: al, bl, cl, etc. (lower 8 bits)

```
rax (64 bits):  [                                ]
eax (32 bits):              [            ]
ax (16 bits):                       [    ]
al (8 bits):                          [  ]
```

## Caller-Saved vs Callee-Saved

### Caller-Saved (Volatile) - Can be modified by called function
- rax, rcx, rdx, rsi, rdi, r8, r9, r10, r11
- If you need these values after calling another function, save them first!

### Callee-Saved (Non-Volatile) - Must be preserved
- rbx, rbp, r12, r13, r14, r15, rsp
- If your function uses these, you must save and restore them

## Special Purpose Registers

- **rsp**: Stack pointer - always points to the top of the stack
- **rbp**: Base pointer - often used to reference function parameters and local variables
- **rip**: Instruction pointer - points to the next instruction (can't directly modify)

## Common Patterns

**Setting a register to zero:**
```asm
xor rax, rax    ; Fast way to zero a register
```

**Moving values:**
```asm
mov rax, 42     ; rax = 42
mov rbx, rax    ; rbx = rax
```

**Working with memory:**
```asm
mov rax, [rdi]      ; Load value from memory address in rdi
mov [rsi], rax      ; Store rax to memory address in rsi
```
