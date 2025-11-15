section .text
    global _my_memmove

; void *my_memmove(void *dest, const void *src, size_t n)
; Input: rdi = pointer to destination
;        rsi = pointer to source
;        rdx = number of bytes to copy
; Output: rax = original pointer to dest
; Note: Handles overlapping regions correctly

_my_memmove:
    push rdi                     ; save original dest pointer
    mov rcx, rdx                 ; rcx = count

    ; Check if we need to copy backward or forward
    ; If dest < src, copy forward (safe)
    ; If dest > src, check for overlap and copy backward if needed
    cmp rdi, rsi
    je .done                     ; if dest == src, nothing to do
    jb .forward                  ; if dest < src, copy forward

    ; dest > src: check if regions overlap
    ; overlap if: src + n > dest (i.e., dest < src + n)
    mov rax, rsi
    add rax, rdx                 ; rax = src + n
    cmp rdi, rax
    jae .forward                 ; if dest >= src + n, no overlap, copy forward

.backward:
    ; Copy backward (from end to start) to handle overlap
    ; Point to the last byte of each region
    add rdi, rcx
    add rsi, rcx
    dec rdi
    dec rsi

    std                          ; set direction flag (decrement)
    rep movsb                    ; copy backward
    cld                          ; clear direction flag (restore to increment)
    jmp .done

.forward:
    ; Copy forward (normal direction)
    rep movsb                    ; copy forward

.done:
    pop rax                      ; restore original dest pointer to return
    ret
