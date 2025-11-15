section .text
    global _my_read

; ssize_t my_read(int fd, void *buf, size_t count)
; Input: rdi = file descriptor
;        rsi = pointer to buffer
;        rdx = number of bytes to read
; Output: rax = number of bytes read, or -1 on error
;
; System call: read(fd, buf, count)
; macOS syscall number: 0x2000003 (read = 3, with macOS offset 0x2000000)

_my_read:
    ; Arguments are already in the correct registers:
    ; rdi = fd, rsi = buf, rdx = count

    mov rax, 0x2000003           ; syscall number for read on macOS
    syscall                      ; invoke system call

    ; On macOS, syscall sets carry flag on error
    ; If CF is set, rax contains errno (positive), we need to return -1
    jc .error                    ; jump if carry (error occurred)
    ret                          ; success: rax contains bytes read

.error:
    mov rax, -1                  ; return -1 on error
    ret
