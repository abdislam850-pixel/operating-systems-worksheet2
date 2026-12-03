#include "input_buffer.h"
#include "interrupts.h"
#include "pic.h"
#include "keyboard.h"
#include "frame_buffer.h"
#include "io.h"

static struct IDTDescriptor idt[256];
static struct IDT idt_pointer;

void interrupts_install_idt(void)
{
    u32int address = (u32int)interrupt_handler_33;
    u16int cs;

    __asm__ volatile ("mov %%cs, %0" : "=r"(cs));

    disable_hardware_interrupts();

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    idt[33].offset_low = address & 0xFFFF;
    idt[33].segment_selector = cs;
    idt[33].reserved = 0;
    idt[33].type_and_attr = 0x8E;
    idt[33].offset_high = address >> 16;

    idt_pointer.size = sizeof(idt) - 1;
    idt_pointer.address = (u32int)idt;

    load_idt((u32int)&idt_pointer);

    outb(PIC_1_DATA, 0xFD);
    outb(PIC_2_DATA, 0xFF);

    enable_hardware_interrupts();
}

void interrupt_handler(void)
{
    u8int scan_code = keyboard_read_scan_code();
    char c = keyboard_scan_code_to_ascii(scan_code);
    if (c != 0)
        input_buffer_add(c);

    if (c == '\b')
        fb_backspace();
    else if (c != 0)
        fb_putchar(c);

    pic_acknowledge(INTERRUPTS_KEYBOARD);
}
