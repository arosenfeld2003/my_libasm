; The strchr() function locates the first occurrence of c (converted to a char) in the string pointed to by s.
; The terminating null character is considered to be part of the string;
; therefore if c is ‘\0’, the function locates the terminating ‘\0’.

; SYNTAX:
; char *strchr(const char *s, int c);

; RETURN VALUES
; returns a pointer to the located character, or NULL if the character does not appear in the string.

_my_strchr:
    ; What registers for input? (s = ?, c = ?) -> rdi, rsi
    ; What register for output? -> rax
    ; How do you return NULL in assembly? (hint: NULL = 0) -> xor rax, rax
    ; How do you return a pointer to a character? (hint: calculate the address) -> rdi is the address?

.loop:
    ; cmp byte [rdi], rsi     ; compare current byte of string with char  => WRONG -> DIFFERENT SIZES!

    movzx eax, byte [rdi]       ; load one byte from string (zero indexed)

    ; Why eax instead of rax?
    ; Using eax (32-bit) automatically zero-extends into rax (64-bit).
    ; This is convenient for returning small values.
    ; so could we have just loaded into rax -> it just would have taken up more space?
    ; YES -> Loading into rax would work fine—you'd get the same result.
    ; The only difference is instruction size.
    ; Why eax is preferred ->
    ; Writing to a 32-bit register (eax) uses a shorter encoding
    ; than writing to the full 64-bit register (rax).
    ; In x86-64, when you write to a 32-bit register,
    ; the CPU automatically zero-extends the upper 32 bits of the 64-bit register.
    ; So movzx eax, byte [rdi] accomplishes what you need in fewer bytes
    ; than movzx rax, byte [rdi].

    ; al is the lowest byte of rax
    ; sil is the lowest byte of rsi
    ; compare current char (lower 8 bits of rax) with target (lower 8 bits of rsi)
    cmp al, sil
    je .found           ; if they match, jump to the .found label

    test al, al
    ; test performs a bitwise AND between two operands and sets CPU flags based on the result...
    ; but doesn't store the result anywhere.
    ; test al, al ANDs al with itself -> if al is 0, this would set the zero flag
    ; if zero flag is set (null) and we didn't find a match,  jump to the 'not_found' label
    je .not_found

    inc rdi     ; move to the next char to check
    jmp .loop   ;repeat

.found:
    mov rax, rdi        ; move rdi (the byte that matches the char) into rax
    ret                 ; rax is retured by default, so we return the matched char!

.not_found:
    xor rax, rax        ; we've reached the end, not found the char, zero out rax
    ret                 ; default return null ('/0')

