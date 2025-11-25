    .section .text
    .global syscall3
    .global syscall6
    .global syscall

# -----------------------------------------------------------------------------
# syscall3 - wrapper for system calls with up to 3 arguments
# -----------------------------------------------------------------------------
syscall3:
    mov %rdi, %rax      # syscall number
    mov %rsi, %rdi      # arg1
    mov %rdx, %rsi      # arg2
    mov %rcx, %rdx      # arg3
    syscall
    ret

# -----------------------------------------------------------------------------
# syscall6 - wrapper for system calls with up to 6 arguments
# -----------------------------------------------------------------------------
syscall6:
    mov %rdi, %rax      # syscall number
    mov %rsi, %rdi      # arg1
    mov %rdx, %rsi      # arg2
    mov %rcx, %rdx      # arg3
    mov %r8,  %r10      # arg4
    mov %r9,  %r8       # arg5
    mov 8(%rsp), %r9    # arg6 from stack
    syscall
    ret

# -----------------------------------------------------------------------------
# syscall - alias for syscall6
# -----------------------------------------------------------------------------
syscall:
    jmp syscall6

    .section .note.GNU-stack,"",%progbits
