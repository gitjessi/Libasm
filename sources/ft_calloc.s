
global ft_calloc
extern malloc

section .text

ft_calloc:
    push r12
    push r13
    sub rsp, 8

    ; Calculer nmemb * size
    mov rax, rdi
    mul rsi

    ; Vérifier le dépassement de capacité
    test rdx, rdx
    jne .error

    ; Conserver la taille totale
    mov r12, rax

    ; Allouer la mémoire
    mov rdi, rax
    call malloc wrt ..plt

    ; Vérifier si malloc a réussi
    test rax, rax
    je .error

    ; Conserver l'adresse initiale
    mov r13, rax

    ; Préparer la boucle
    mov rdi, r13
    mov rcx, r12

.loop:
    test rcx, rcx
    je .done

    ; Écrire zéro dans l'octet courant
    mov byte [rdi], 0

    ; Passer à l'octet suivant
    inc rdi

    ; Diminuer le compteur
    dec rcx

    jmp .loop

.done:
    ; Retourner l'adresse initiale
    mov rax, r13

    ; Restaurer la pile et les registres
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
