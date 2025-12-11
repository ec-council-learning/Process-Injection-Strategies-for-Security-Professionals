.global _start

.section .text
_start:
    # Save registers that we'll modify
    push %rax
    push %rdi
    push %rsi
    push %rdx
    push %rcx
    push %r11

    # Write syscall
    mov $1, %rax           # syscall number for write
    mov $1, %rdi           # file descriptor (stdout)
    lea message(%rip), %rsi # pointer to message
    mov $13, %rdx          # message length
    syscall

    # Restore registers
    pop %r11
    pop %rcx
    pop %rdx
    pop %rsi
    pop %rdi
    pop %rax

    # Return to the caller
    ret

message:
    .ascii "Hello World!\n"
