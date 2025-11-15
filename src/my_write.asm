section .text
    global _my_write

; ssize_t my_write(int fd, const void *buf, size_t count)
; Input: rdi = file descriptor
;        rsi = pointer to buffer
;        rdx = number of bytes to write
; Output: rax = number of bytes written, or -1 on error
;
; System call: write(fd, buf, count)
; macOS syscall number: 0x2000004 (write = 4, with macOS offset 0x2000000)

_my_write:
    ; Arguments are already in the correct registers:
    ; rdi = fd, rsi = buf, rdx = count

    mov rax, 0x2000004           ; syscall number for write on macOS
    syscall                      ; invoke system call

    ; On macOS, syscall sets carry flag on error
    ; If CF is set, rax contains errno (positive), we need to return -1
    jc .error                    ; jump if carry (error occurred)
    ret                          ; success: rax contains bytes written

.error:
    mov rax, -1                  ; return -1 on error
    ret
