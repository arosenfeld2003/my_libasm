section .text
    global _my_strncmp

; int my_strncmp(const char *s1, const char *s2, size_t n)
; Input: rdi = pointer to first string
;        rsi = pointer to second string
;        rdx = maximum number of characters to compare
; Output: rax = 0 if equal, negative if s1 < s2, positive if s1 > s2

_my_strncmp:
    test rdx, rdx                ; check if n == 0
    jz .equal                    ; if n == 0, return 0 (equal)

.loop:
    movzx eax, byte [rdi]        ; load byte from s1 (zero-extended)
    movzx ecx, byte [rsi]        ; load byte from s2 (zero-extended)

    cmp al, cl                   ; compare characters
    jne .different               ; if different, return difference

    test al, al                  ; check if we hit null terminator
    jz .equal                    ; if null in both (since al == cl), strings are equal

    inc rdi                      ; move to next character in s1
    inc rsi                      ; move to next character in s2
    dec rdx                      ; decrement counter
    jz .equal                    ; if counter reaches 0, strings are equal within n

    jmp .loop                    ; repeat

.different:
    sub eax, ecx                 ; return s1[i] - s2[i]
    ret

.equal:
    xor eax, eax                 ; return 0
    ret
