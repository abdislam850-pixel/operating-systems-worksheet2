#ifndef INCLUDE_INTERRUPTS_H
#define INCLUDE_INTERRUPTS_H

#include "types.h"

#define INTERRUPTS_KEYBOARD 33
#define INTERRUPTS_DESCRIPTOR_COUNT 256

struct IDTDescriptor {
    u16int offset_low;
    u16int segment_selector;
    u8int reserved;
    u8int type_and_attr;
    u16int offset_high;
} __attribute__((packed));

struct IDT {
    u16int size;
    u32int address;
} __attribute__((packed));

void interrupts_install_idt(void);
void interrupt_handler(void);
void load_idt(u32int address);
void interrupt_handler_33(void);
void enable_hardware_interrupts(void);
void disable_hardware_interrupts(void);

#endif
