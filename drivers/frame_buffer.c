#include "frame_buffer.h"

#define WIDTH 80
#define HEIGHT 25

extern void outb(unsigned short port, unsigned char value);

static volatile unsigned short *fb =
    (volatile unsigned short *)0xB8000;

static unsigned short cursor = 0;
static unsigned char color = 0x0F;

static void update_cursor(void)
{
    outb(0x3D4, 14);
    outb(0x3D5, cursor >> 8);
    outb(0x3D4, 15);
    outb(0x3D5, cursor & 0xFF);
}

void fb_move(unsigned short x, unsigned short y)
{
    if (x < WIDTH && y < HEIGHT)
    {
        cursor = y * WIDTH + x;
        update_cursor();
    }
}

void fb_set_color(unsigned char foreground,
                  unsigned char background)
{
    color = ((background & 15) << 4) | (foreground & 15);
}

void fb_clear(void)
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        fb[i] = ((unsigned short)color << 8) | ' ';
    }

    cursor = 0;
    update_cursor();
}

void fb_putchar(char c)
{
    if (c == '\n')
    {
        cursor = ((cursor / WIDTH) + 1) * WIDTH;
    }
    else
    {
        fb[cursor] = ((unsigned short)color << 8)
                     | (unsigned char)c;
        cursor++;
    }

    if (cursor >= WIDTH * HEIGHT)
    {
        cursor = 0;
    }

    update_cursor();
}

void fb_write(const char *text)
{
    while (*text)
    {
        fb_putchar(*text);
        text++;
    }
}

void fb_write_number(int number)
{
    char digits[10];
    int i = 0;
    unsigned int value;

    if (number < 0)
    {
        fb_putchar('-');
        value = 0u - (unsigned int)number;
    }
    else
    {
        value = (unsigned int)number;
    }

    do
    {
        digits[i++] = '0' + value % 10;
        value /= 10;
    }
    while (value > 0);

    while (i > 0)
    {
        fb_putchar(digits[--i]);
    }
}
void fb_backspace(void)
{
    if (cursor > 0)
    {
        cursor--;
        fb[cursor] = ((unsigned short)color << 8) | ' ';
        update_cursor();
    }
}
