global loader

extern sum_of_three
extern multiply
extern subtract

MAGIC_NUMBER equ 0x1BADB002
FLAGS equ 0x0
CHECKSUM equ -MAGIC_NUMBER
STACK_SIZE equ 4096

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov esp, stack_top

    push 30
    push 20
    push 10
    call sum_of_three
    add esp, 12
    mov ebx, eax

    push 7
    push 6
    call multiply
    add esp, 8
    mov ecx, eax

    push 15
    push 50
    call subtract
    add esp, 8
    mov edx, eax

.loop:
    jmp .loop

section .bss
align 16
stack_bottom:
    resb STACK_SIZE
stack_top: