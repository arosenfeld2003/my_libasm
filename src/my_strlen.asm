section .text
    global _my_strlen

; size_t my_strlen(const char *s)
; Input: rdi = pointer to null-terminated string
; Output: rax = length of string (number of bytes before null terminator)

_my_strlen:
    xor rax, rax                ; counter = 0

.loop:
    cmp byte [rdi + rax], 0     ; if string[counter] == '\0'
    je .done                     ; goto done
    inc rax                      ; counter++
    jmp .loop                    ; repeat

.done:
    ret                          ; return counter (in rax)
