global load_idt
global interrupt_handler_33
global enable_hardware_interrupts
global disable_hardware_interrupts

extern interrupt_handler

section .text

load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret

interrupt_handler_33:
    pusha
    cld
    call interrupt_handler
    popa
    iret

enable_hardware_interrupts:
    sti
    ret

disable_hardware_interrupts:
    cli
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
