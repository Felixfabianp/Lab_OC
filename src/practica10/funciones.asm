section .text
global set_bit
global get_bit

set_bit:
    push ebp
    mov ebp, esp

    push esi

    mov esi, [ebp + 8]
    movzx ecx, byte [ebp + 12]

    mov edx, 1
    shl edx, cl
    or byte [esi], dl

    pop esi
    leave
    ret

get_bit:
    push ebp
    mov ebp, esp

    movzx ecx, byte [ebp + 12]
    movzx eax, byte [ebp + 8]

    shr eax, cl
    and eax, 1

    leave
    ret