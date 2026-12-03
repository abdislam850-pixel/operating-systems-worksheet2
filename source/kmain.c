#include "../drivers/input_buffer.h"
#include "../drivers/interrupts.h"
#include "../drivers/frame_buffer.h"

int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}

int multiply(int a, int b)
{
    return a * b;
}

int subtract(int a, int b)
{
    return a - b;
}

void kmain(void)
{
    fb_set_color(15, 0);
    fb_clear();

    fb_set_color(10, 0);
    fb_write("Welcome to my Tiny OS!\n\n");

    fb_set_color(15, 0);
    fb_write("Addition: ");
    fb_write_number(sum_of_three(10, 20, 30));

    fb_write("\nMultiplication: ");
    fb_write_number(multiply(6, 7));

    fb_write("\nSubtraction: ");
    fb_write_number(subtract(50, 15));

    fb_move(10, 10);
    fb_set_color(14, 0);
    fb_write("Framebuffer test successful!");
    fb_write("\n\nType something:\n");
    interrupts_install_idt();
    char buffer[128];
    readline(buffer, sizeof(buffer));
    fb_write("\nReceived: ");
    fb_write(buffer);
    fb_putchar(10);
}