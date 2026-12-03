#ifndef INCLUDE_PIC_H
#define INCLUDE_PIC_H

#include "types.h"

#define PIC_1 0x20
#define PIC_2 0xA0

#define PIC_1_COMMAND PIC_1
#define PIC_1_DATA (PIC_1 + 1)
#define PIC_2_COMMAND PIC_2
#define PIC_2_DATA (PIC_2 + 1)

#define PIC_1_OFFSET 0x20
#define PIC_2_OFFSET 0x28
#define PIC_EOI 0x20

void pic_remap(u8int offset1, u8int offset2);
void pic_acknowledge(u32int interrupt);

#endif
