#ifndef FRAME_BUFFER_H
#define FRAME_BUFFER_H

void fb_move(unsigned short x, unsigned short y);
void fb_set_color(unsigned char foreground, unsigned char background);
void fb_clear(void);
void fb_putchar(char c);
void fb_write(const char *text);
void fb_write_number(int number);

void fb_backspace(void);
#endif