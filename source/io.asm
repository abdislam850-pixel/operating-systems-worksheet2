global outb

section .text

outb:
    mov dx, [esp + 4]
    mov al, [esp + 8]
    out dx, al
    ret

section .note.GNU-stack noalloc noexec nowrite progbitss