section .text
    global _my_strcmp

; int my_strcmp(const char *s1, const char *s2)
; Input: rdi = pointer to first string
;        rsi = pointer to second string
; Output: rax = 0 if equal, negative if s1 < s2, positive if s1 > s2

_my_strcmp:
.loop:
    movzx eax, byte [rdi]        ; load byte from s1 (zero-extended to eax)
    movzx edx, byte [rsi]        ; load byte from s2 (zero-extended to edx)

    cmp al, dl                   ; compare characters
    jne .different               ; if different, return difference

    test al, al                  ; check if we hit null terminator
    jz .equal                    ; if null in both (since al == dl), strings are equal

    inc rdi                      ; move to next character in s1
    inc rsi                      ; move to next character in s2
    jmp .loop                    ; repeat

.different:
    sub eax, edx                 ; return s1[i] - s2[i]
    ret

.equal:
    xor eax, eax                 ; return 0
    ret
