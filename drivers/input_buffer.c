#include "input_buffer.h"
#include "frame_buffer.h"

static char input_buffer[INPUT_BUFFER_SIZE];
static volatile unsigned int head = 0;
static volatile unsigned int tail = 0;

void input_buffer_add(char c)
{
    unsigned int next = (head + 1) % INPUT_BUFFER_SIZE;

    if (next != tail)
    {
        input_buffer[head] = c;
        head = next;
    }
}

char getc(void)
{
    char c;

    __asm__ volatile ("cli" ::: "memory");

    while (head == tail)
        __asm__ volatile ("sti; hlt; cli" ::: "memory");

    c = input_buffer[tail];
    tail = (tail + 1) % INPUT_BUFFER_SIZE;

    __asm__ volatile ("sti" ::: "memory");

    return c;
}

void readline(char *buffer, unsigned int size)
{
    unsigned int i = 0;
    char c;

    if (size == 0)
        return;

    while (1)
    {
        c = getc();

        if (c == '\n')
        {
            fb_putchar('\n');
            break;
        }

        if (c == '\b')
        {
            if (i > 0)
            {
                i--;
                fb_backspace();
            }
        }
        else if (i < size - 1)
        {
            buffer[i++] = c;
            fb_putchar(c);
        }
    }

    buffer[i] = '\0';
}
