.text
.global syscall
.type syscall, @function
syscall:
    # System V AMD64 function arguments -> Linux syscall registers
    mov %rdi, %rax     # number
    mov %rsi, %rdi     # arg1
    mov %rdx, %rsi     # arg2
    mov %rcx, %rdx     # arg3
    mov %r8,  %r10     # arg4
    mov %r9,  %r8      # arg5
    mov 8(%rsp), %r9   # arg6 (above the return address)
    syscall
    ret                # result in %rax
.size syscall, . - syscall

.section .note.GNU-stack,"",@progbits
