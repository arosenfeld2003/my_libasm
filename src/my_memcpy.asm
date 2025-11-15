section .text
    global _my_memcpy

; void *my_memcpy(void *dest, const void *src, size_t n)
; Input: rdi = pointer to destination
;        rsi = pointer to source
;        rdx = number of bytes to copy
; Output: rax = original pointer to dest
; Note: Does NOT handle overlapping regions (undefined behavior if overlap)

_my_memcpy:
    push rdi                     ; save original dest pointer
    mov rcx, rdx                 ; rcx = count (rep uses rcx as counter)

    ; rep movsb: copy byte from [rsi] to [rdi], increment both, decrement rcx, repeat
    rep movsb

    pop rax                      ; restore original dest pointer to return
    ret
