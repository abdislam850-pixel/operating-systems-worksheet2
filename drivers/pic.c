#include "pic.h"
#include "io.h"

void pic_remap(u8int offset1, u8int offset2)
{
    outb(PIC_1_COMMAND, 0x11);
    outb(PIC_2_COMMAND, 0x11);

    outb(PIC_1_DATA, offset1);
    outb(PIC_2_DATA, offset2);

    outb(PIC_1_DATA, 4);
    outb(PIC_2_DATA, 2);

    outb(PIC_1_DATA, 0x01);
    outb(PIC_2_DATA, 0x01);

    outb(PIC_1_DATA, 0xFF);
    outb(PIC_2_DATA, 0xFF);
}

void pic_acknowledge(u32int interrupt)
{
    if (interrupt >= PIC_2_OFFSET)
        outb(PIC_2_COMMAND, PIC_EOI);

    outb(PIC_1_COMMAND, PIC_EOI);
}
