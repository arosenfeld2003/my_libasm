# Common x86-64 Instructions

## Data Movement

### MOV - Move data
```asm
mov dest, source    ; dest = source

mov rax, 42         ; rax = 42 (immediate value)
mov rax, rbx        ; rax = rbx (register to register)
mov rax, [rdi]      ; rax = *rdi (load from memory)
mov [rdi], rax      ; *rdi = rax (store to memory)
mov byte [rdi], 0   ; Store a single byte
```

### LEA - Load Effective Address
```asm
lea rax, [rdi + 8]  ; rax = rdi + 8 (address calculation, no memory access)
lea rsi, [rel msg]  ; rsi = address of msg (RIP-relative addressing)
```

## Arithmetic

### Basic Operations
```asm
add rax, rbx        ; rax = rax + rbx
sub rax, rbx        ; rax = rax - rbx
inc rax             ; rax = rax + 1
dec rax             ; rax = rax - 1
neg rax             ; rax = -rax
```

### Multiplication & Division
```asm
imul rax, rbx       ; rax = rax * rbx (signed)
mul rbx             ; rdx:rax = rax * rbx (unsigned, result in two registers)
div rbx             ; rax = rdx:rax / rbx, rdx = remainder
```

## Logic Operations

```asm
and rax, rbx        ; rax = rax & rbx (bitwise AND)
or rax, rbx         ; rax = rax | rbx (bitwise OR)
xor rax, rbx        ; rax = rax ^ rbx (bitwise XOR)
not rax             ; rax = ~rax (bitwise NOT)

xor rax, rax        ; Common idiom: zero a register (rax = 0)
```

## Comparison

### CMP - Compare
```asm
cmp rax, rbx        ; Compare rax and rbx (sets flags, doesn't store result)
cmp byte [rdi], 0   ; Compare byte in memory with 0
cmp rax, 42         ; Compare rax with immediate value
```

The `cmp` instruction subtracts the second operand from the first but only sets flags (doesn't store the result).

### TEST - Bitwise Test
```asm
test rax, rax       ; Test if rax is zero (common pattern)
test al, al         ; Test if low byte is zero
```

## Control Flow

### Unconditional Jump
```asm
jmp label           ; Jump to label (always)
```

### Conditional Jumps (used after CMP or TEST)

**Equality:**
```asm
je label            ; Jump if Equal (ZF=1)
jne label           ; Jump if Not Equal (ZF=0)
```

**Signed comparisons:**
```asm
jg label            ; Jump if Greater (signed)
jge label           ; Jump if Greater or Equal (signed)
jl label            ; Jump if Less (signed)
jle label           ; Jump if Less or Equal (signed)
```

**Unsigned comparisons:**
```asm
ja label            ; Jump if Above (unsigned >)
jae label           ; Jump if Above or Equal (unsigned >=)
jb label            ; Jump if Below (unsigned <)
jbe label           ; Jump if Below or Equal (unsigned <=)
```

**Common patterns:**
```asm
cmp rax, 0
je .handle_zero     ; If rax == 0, go to handle_zero

cmp byte [rdi], 0
jne .continue       ; If byte is not zero, continue

test rax, rax
jz .is_zero         ; If rax is zero, go to is_zero
```

## Stack Operations

```asm
push rax            ; Push rax onto stack (rsp -= 8, [rsp] = rax)
pop rax             ; Pop from stack into rax (rax = [rsp], rsp += 8)
```

**Note:** Each push/pop moves the stack pointer by 8 bytes (64-bit values).

## Function Calls

```asm
call function       ; Push return address and jump to function
ret                 ; Pop return address and jump to it
```

## String/Memory Operations

These instructions work with rsi (source) and rdi (destination):

```asm
movsb               ; Move byte: [rdi++] = [rsi++]
movsq               ; Move qword (8 bytes): [rdi++] = [rsi++]
stosb               ; Store byte: [rdi++] = al
stosq               ; Store qword: [rdi++] = rax
lodsb               ; Load byte: al = [rsi++]
rep stosb           ; Repeat stosb rcx times
rep movsb           ; Repeat movsb rcx times
```

**Example: memset(rdi, al, rcx)**
```asm
rep stosb           ; Repeat: [rdi++] = al, rcx times
```

## Practical Examples

### Zero a register
```asm
xor rax, rax        ; Efficient way to set rax = 0
```

### Loop through a string
```asm
.loop:
    mov al, byte [rdi]  ; Load current byte
    test al, al         ; Check if it's zero
    jz .done            ; If zero, exit loop
    inc rdi             ; Move to next byte
    jmp .loop           ; Repeat
.done:
```

### Compare two values and branch
```asm
cmp rax, rbx
je .equal           ; If rax == rbx
jg .greater         ; If rax > rbx (signed)
; Otherwise rax < rbx
```

### Access array element
```asm
; array[i] where array is in rdi, i is in rax, element size is 8 bytes
mov rbx, [rdi + rax * 8]    ; rbx = array[i]
```

## Size Specifiers

When accessing memory, specify the size:

```asm
mov al, byte [rdi]      ; Load 1 byte
mov ax, word [rdi]      ; Load 2 bytes
mov eax, dword [rdi]    ; Load 4 bytes
mov rax, qword [rdi]    ; Load 8 bytes
```

Common sizes:
- **byte**: 1 byte (8 bits)
- **word**: 2 bytes (16 bits)
- **dword**: 4 bytes (32 bits) - "double word"
- **qword**: 8 bytes (64 bits) - "quad word"
