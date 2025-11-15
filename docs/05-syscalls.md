# System Calls on macOS

## Overview

System calls are the interface between user programs and the kernel. They allow programs to request services from the operating system (file I/O, process management, etc.).

## macOS Syscall Numbering

On macOS (and BSD systems), syscalls are categorized into different classes, each with a different base offset:

- **BSD syscalls**: `0x2000000` (most common, includes read/write)
- **Mach syscalls**: `0x1000000` (Mach kernel calls)
- **Machine-dependent**: `0x3000000`
- **Unix syscalls**: `0x2000000` (same as BSD)

### The 0x2000000 Offset Explained

```c
// From XNU kernel source (osfmk/mach/i386/syscall_sw.h)
#define SYSCALL_CLASS_SHIFT  24
#define SYSCALL_CLASS_MASK   (0xFF << SYSCALL_CLASS_SHIFT)
#define SYSCALL_NUMBER_MASK  (~SYSCALL_CLASS_MASK)

#define SYSCALL_CLASS_UNIX   2  // 0x02000000
```

The syscall number is composed of:
- **Upper 8 bits**: Class (0x02 for BSD/Unix)
- **Lower 24 bits**: Syscall number within that class

Example:
```
0x2000004 = 0x02 << 24 | 4
          = BSD class | write syscall
```

## Common Syscall Numbers

| Syscall | Linux | macOS (BSD) | Description |
|---------|-------|-------------|-------------|
| read    | 0     | 0x2000003   | Read from file descriptor |
| write   | 1     | 0x2000004   | Write to file descriptor |
| open    | 2     | 0x2000005   | Open file |
| close   | 3     | 0x2000006   | Close file descriptor |
| exit    | 60    | 0x2000001   | Exit process |

## Making a Syscall in x86-64 Assembly

### On Linux:
```asm
mov rax, 1          ; syscall number (write)
mov rdi, 1          ; fd (stdout)
mov rsi, msg        ; buffer
mov rdx, len        ; count
syscall             ; invoke
```

### On macOS:
```asm
mov rax, 0x2000004  ; syscall number (write) with BSD class
mov rdi, 1          ; fd (stdout)
mov rsi, msg        ; buffer
mov rdx, len        ; count
syscall             ; invoke
```

## Calling Convention for Syscalls

System V AMD64 ABI (used by both Linux and macOS):

| Argument | Register |
|----------|----------|
| Syscall# | rax      |
| Arg 1    | rdi      |
| Arg 2    | rsi      |
| Arg 3    | rdx      |
| Arg 4    | r10      |
| Arg 5    | r8       |
| Arg 6    | r9       |

**Return value**: `rax`

## Error Handling

### Linux:
- Returns negative errno on error
- Example: `-EBADF` (-9) for bad file descriptor

### macOS:
- Returns -1 on error
- Sets carry flag (CF) on error
- Actual errno stored in thread-local storage

Example error handling on macOS:
```asm
syscall
jc .error           ; jump if carry flag set
; success path
ret

.error:
; rax contains -1
; errno can be retrieved via __error() function
ret
```

## Official Sources

### Primary Sources (Apple)

1. **XNU Kernel Source Code** (Official Apple open source):
   - **Syscall Master List**:
     - File: `bsd/kern/syscalls.master`
     - URL: https://github.com/apple-oss-distributions/xnu/blob/main/bsd/kern/syscalls.master
     - Direct verification: Search for "write" shows entry `4`

   - **Syscall Class Definitions**:
     - File: `osfmk/mach/i386/syscall_sw.h`
     - URL: https://github.com/apple-oss-distributions/xnu/blob/main/osfmk/mach/i386/syscall_sw.h
     - Shows `SYSCALL_CLASS_UNIX = 2` (0x2000000)

2. **System Headers on Your Mac**:
   ```bash
   # View syscall numbers (official system headers)
   cat /usr/include/sys/syscall.h | grep SYS_write
   # Output: #define SYS_write  4

   # View all syscall definitions
   less /usr/include/sys/syscall.h
   ```

3. **Apple Developer Documentation**:
   - **System Call Reference**: (legacy, but official)
     - Available in Xcode documentation archives
   - **XNU Source Browser**: https://opensource.apple.com/source/xnu/
     - Official Apple open source release portal

### Secondary Sources (BSD/Unix Standards)

4. **FreeBSD Documentation** (macOS kernel is based on FreeBSD):
   - **syscall(2) man page**: https://www.freebsd.org/cgi/man.cgi?query=syscall&sektion=2
   - **write(2) man page**: https://www.freebsd.org/cgi/man.cgi?query=write&sektion=2
   - Shows identical syscall numbering to macOS

5. **System V ABI (AMD64 Architecture)**:
   - **Official ABI Document**: https://gitlab.com/x86-psABIs/x86-64-ABI
   - **PDF**: https://refspecs.linuxbase.org/elf/x86_64-abi-0.99.pdf
   - Section A.2.1: Syscall calling convention (registers)

### Verification on Your System

**Direct verification commands** you can run:

```bash
# 1. Check syscall.h header
grep "define SYS_" /usr/include/sys/syscall.h | head -20

# 2. Verify write syscall number
grep "SYS_write" /usr/include/sys/syscall.h
# Expected output: #define SYS_write  4

# 3. Check class offset (requires XNU source)
# Download: https://github.com/apple-oss-distributions/xnu
# Then: grep "SYSCALL_CLASS" xnu/osfmk/mach/i386/syscall_sw.h

# 4. Trace actual syscall in action
sudo dtruss -t write ls 2>&1 | head -5
# Shows write() syscalls with actual syscall number

# 5. Disassemble actual write function
otool -tV /usr/lib/system/libsystem_kernel.dylib | grep -A10 "^_write:"
# Shows the actual assembly including syscall instruction
```

### Academic and Reference Sources

6. **AMD64 Architecture Programmer's Manual**:
   - **Volume 3**: https://www.amd.com/content/dam/amd/en/documents/processor-tech-docs/programmer-references/24594.pdf
   - Chapter on SYSCALL instruction (page 304-306)

7. **Intel Software Developer's Manual**:
   - **Volume 2B**: Instruction Set Reference (M-U)
   - SYSCALL instruction specification
   - https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html

8. **POSIX.1-2017 (IEEE Std 1003.1)**:
   - **write() specification**: https://pubs.opengroup.org/onlinepubs/9699919799/functions/write.html
   - Defines behavior but not syscall numbers (OS-specific)

### Community Documentation

9. **OSDev Wiki** (well-sourced community resource):
   - **System V ABI**: https://wiki.osdev.org/System_V_ABI
   - **Syscalls**: https://wiki.osdev.org/SYSCALL
   - Cites official sources

10. **Chromium OS Documentation**:
    - **Linux Syscall Support**: https://chromium.googlesource.com/chromiumos/docs/+/master/constants/syscalls.md
    - Shows cross-platform syscall numbers

## Practical Verification

### View syscall numbers on your Mac:
```bash
less /usr/include/sys/syscall.h
```

### Trace syscalls:
```bash
# Trace a program's syscalls
sudo dtruss -c ls 2>&1 | grep write

# Count syscalls
sudo dtruss -c ls 2>&1 | head -20
```

### Example output:
```
CALL                        COUNT
write                          12
```

## Implementation Example: write()

```asm
global _my_write

_my_write:
    mov rax, 0x2000004    ; BSD class (0x2000000) + write (4)
    ; rdi already contains fd
    ; rsi already contains buffer
    ; rdx already contains count
    syscall
    ret
```

## Differences from Regular Function Calls

| Aspect | Function Call | Syscall |
|--------|--------------|---------|
| Target | User space | Kernel space |
| Mechanism | `call` instruction | `syscall` instruction |
| Context switch | No | Yes (expensive) |
| Register preservation | Caller/callee saved | rax, rcx, r11 clobbered |
| Speed | Fast | Slower (context switch overhead) |

## Security Considerations

- Syscalls are the only way to access privileged operations
- Kernel validates all syscall arguments
- Invalid pointers cause kernel to return -EFAULT
- File descriptor validation prevents unauthorized access

## Tips for Assembly Programming

1. **Always use the full number** (`0x2000004`), not just `4`
2. **Check return values** - syscalls can fail
3. **Understand errno** - error codes tell you what went wrong
4. **Minimize syscalls** - they're expensive (context switches)
5. **Use buffering** - batch operations when possible

## Common Pitfalls

1. **Forgetting the class offset** on macOS
   ```asm
   mov rax, 4        ; WRONG on macOS
   mov rax, 0x2000004  ; CORRECT
   ```

2. **Not checking return values**
   ```asm
   syscall
   ; Always check rax for errors!
   ```

3. **Using wrong registers**
   - Remember: syscalls use `r10`, not `rcx` for 4th arg
   - Regular functions use `rcx` for 4th arg

## Resources

- XNU Source: https://github.com/apple-oss-distributions/xnu
- System V ABI: https://wiki.osdev.org/System_V_ABI
- FreeBSD syscalls: https://www.freebsd.org/cgi/man.cgi?syscall
- AMD64 Architecture Manual: https://www.amd.com/en/support/tech-docs
