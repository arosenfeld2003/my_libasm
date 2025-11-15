section .text
    global _my_memset

; void *my_memset(void *s, int c, size_t n)
; Input: rdi = pointer to memory area
;        rsi = byte value to set (only lower 8 bits used)
;        rdx = number of bytes to set
; Output: rax = original pointer to s

_my_memset:
    push rdi                     ; save original pointer
    mov rcx, rdx                 ; rcx = count (rep uses rcx as counter)
    mov al, sil                  ; al = byte value (lower 8 bits of rsi)

    ; rep stosb: store AL at [rdi], increment rdi, decrement rcx, repeat while rcx != 0
    rep stosb

    pop rax                      ; restore original pointer to return
    ret
