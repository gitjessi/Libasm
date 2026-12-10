
global ft_write
extern __errno_location

section .text

ft_write:
    mov eax, 1
    syscall

    cmp rax, -4095
    jae .error

    ret

.error:
    neg eax
    mov edi, eax

    push rdi
    call __errno_location wrt ..plt
    pop rdi

    mov [rax], edi
    mov rax, -1

    ret
