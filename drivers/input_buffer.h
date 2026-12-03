#ifndef INPUT_BUFFER_H
#define INPUT_BUFFER_H

#define INPUT_BUFFER_SIZE 256

void input_buffer_add(char c);
char getc(void);
void readline(char *buffer, unsigned int size);

#endif
