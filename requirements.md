Reading and writing assembly is a skill. You can see it in a binary way: those you can and those who can't.
This is one of your very rare opportunity to be that person: "wowww, they know how to read assembly." And more important, you will be able to understand what is it really happening when you are calling a function. (copy of parameter, where is it stored the return value, how does the stack work?)

Assembly to machine code. ## What is Assembly? An assembly language is a low-level programming language designed for a specific type of processor. It may be produced by compiling source code from a high-level programming language (such as C/C++) but can also be written from scratch.
It means, it's a language, with lower level instructions. You will have to write more code in order to do the same operation than in a higher level language.

If you are looking how to declare variable, you can't. Variables are called: registers.

It exists multiple languages assembly

For this project we will use nasm 64.

Example of a main() calling the function puts() with "Hello, world":

$>cat hello.asm
global    _main
extern    _puts

section   .text
_main:      push      rbx           ; Call stack must be aligned
lea       rdi, [rel message]      ; First argument is address of message
call      _puts                   ; puts(message)
pop       rbx                     ; Fix up stack before returning
ret

section   .data
message:  db        "Hello, world", 0       ; Strings need a zero byte at the end
$>
How to compile?
# OS X
# $>nasm -fmacho64 hello.asm

# Linux
$> nasm -felf hello.asm

# We are using gcc for the linker.
$>gcc hello.o -o hello
$>./hello
$>
Technical specifications
Here's what your my_libasm should have

- strlen      -> my_strlen
- strchr      -> my_strchr
- memset      -> my_memset
- memcpy      -> my_memcpy
- strcmp      -> my_strcmp
- memmove     -> my_memmove

- strncmp     -> my_strncmp
- strcasecmp  -> my_strcasecmp
- index       -> my_index

- read        -> my_read
- write       -> my_write