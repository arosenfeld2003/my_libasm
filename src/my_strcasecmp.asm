section .text
    global _my_strcasecmp

; int my_strcasecmp(const char *s1, const char *s2)
; Input: rdi = pointer to first string
;        rsi = pointer to second string
; Output: rax = 0 if equal (case-insensitive), negative if s1 < s2, positive if s1 > s2

_my_strcasecmp:
.loop:
    movzx eax, byte [rdi]        ; load byte from s1 (zero-extended)
    movzx edx, byte [rsi]        ; load byte from s2 (zero-extended)

    ; Convert s1 char to lowercase if it's uppercase (A-Z)
    cmp al, 'A'
    jb .s1_done                  ; if < 'A', not uppercase
    cmp al, 'Z'
    ja .s1_done                  ; if > 'Z', not uppercase
    add al, 32                   ; convert to lowercase (A->a is +32)

.s1_done:
    ; Convert s2 char to lowercase if it's uppercase (A-Z)
    cmp dl, 'A'
    jb .s2_done                  ; if < 'A', not uppercase
    cmp dl, 'Z'
    ja .s2_done                  ; if > 'Z', not uppercase
    add dl, 32                   ; convert to lowercase (A->a is +32)

.s2_done:
    ; Compare the (possibly converted) characters
    cmp al, dl
    jne .different               ; if different, return difference

    test al, al                  ; check if we hit null terminator
    jz .equal                    ; if null in both (since al == dl), strings are equal

    inc rdi                      ; move to next character in s1
    inc rsi                      ; move to next character in s2
    jmp .loop                    ; repeat

.different:
    sub eax, edx                 ; return s1[i] - s2[i] (after case conversion)
    ret

.equal:
    xor eax, eax                 ; return 0
    ret
