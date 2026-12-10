global ft_strdup

extern malloc
extern ft_strlen
extern ft_strcpy

section .text

ft_strdup:
    push r12
    push r13
    sub rsp, 8

    mov r12, rdi

    call ft_strlen
    inc rax

    mov rdi, rax
    call malloc wrt ..plt

    test rax, rax
    je .error

    mov r13, rax
    mov rdi, rax
    mov rsi, r12

    call ft_strcpy

    mov rax, r13

    add rsp, 8
    pop r13
    pop r12
    ret

.error:
    xor eax, eax

    add rsp, 8
    pop r13
    pop r12
    ret