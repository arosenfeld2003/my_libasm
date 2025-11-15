section .text
    global _my_strchr

; char *my_strchr(const char *s, int c)
; Input: rdi = pointer to null-terminated string
;        rsi = character to find (only lower 8 bits used)
; Output: rax = pointer to first occurrence of c in s, or NULL if not found

_my_strchr:
    ; Note: strchr should also find the null terminator
    ; We need to check the character BEFORE checking for null

.loop:
    movzx eax, byte [rdi]       ; load current character (zero-extended)
    cmp al, sil                  ; compare with target character (lower 8 bits of rsi)
    je .found                    ; if match, return pointer

    test al, al                  ; check if we hit null terminator
    jz .not_found                ; if null and no match, character not found

    inc rdi                      ; move to next character
    jmp .loop                    ; repeat

.found:
    mov rax, rdi                 ; return pointer to matching character
    ret

.not_found:
    xor rax, rax                 ; return NULL
    ret
