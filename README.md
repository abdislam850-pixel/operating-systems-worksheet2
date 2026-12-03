# Operating Systems - Worksheet 2

## Part 1 - Starting a Tiny OS

### Task 1 - Booting the kernel

The first task was to create a small operating system using
assembly, GRUB and QEMU.

The linker script places the kernel at the memory address
0x00100000. GRUB loads the kernel and transfers control to it.

```asm
mov eax, 0xCAFEBABE
.loop:
    jmp .loop
```

This stores a hexadecimal value in the EAX register.
I checked the QEMU log and confirmed that EAX contained
CAFEBABE, showing that the kernel had successfully booted.

![Boot test](screenshots/task1_complete.png)

### Task 2 - Calling C from Assembly

The kernel was extended to support C functions.
A stack of 4096 bytes was reserved so that functions
could receive arguments and return results.

```asm
push 30
push 20
push 10
call sum_of_three
add esp, 12
```

The arguments are pushed onto the stack and the result
is returned through EAX.

Three functions were tested:

| Function | Expected | Actual |
|---|---:|---:|
| Addition | 60 | 60 |
| Multiplication | 42 | 42 |
| Subtraction | 35 | 35 |

The results were verified using the QEMU monitor
with direct kernel loading.

![C function tests](screenshots/task2_functions.png)

### Task 3 - Framebuffer Driver

The framebuffer driver allows the operating system
to display characters, strings and numbers.

The framebuffer starts at memory address 0xB8000.
Each screen position contains a character and its
colour information.

```c
fb[cursor] = ((unsigned short)color << 8)
             | (unsigned char)c;
```

The driver supports:

- Printing characters and strings
- Printing integers
- Changing text and background colours
- Moving the cursor using X and Y coordinates
- Clearing the screen

The cursor position is calculated using:

```c
cursor = y * WIDTH + x;
```

The kernel was tested by displaying the three calculation
results in QEMU, using different colours and cursor positions.

![Framebuffer test](screenshots/task3_framebuffer.png)

### Building and Running

The Makefile compiles the assembly and C files,
links the kernel and creates the bootable ISO image.

To build:

```bash
make clean && make
```

To run the framebuffer test:

```bash
make run-curses
```

### Acknowledgements

I used lecture materials, Google and YouTube as learning resources throughout this worksheet. I also used ChatGPT to help with code implementation, understanding concepts and troubleshooting errors. All programs were compiled and tested on the UWE CSCT Cloud server.

## Worksheet 2 - Part 2

### Task 1 - Keyboard Input and Interrupts

The keyboard driver reads scan codes from port 0x60 and
converts them into ASCII characters.

The PIC is remapped and the IDT connects interrupt 33
to the keyboard interrupt handler.

```c
u8int scan_code = keyboard_read_scan_code();
char c = keyboard_scan_code_to_ascii(scan_code);
```

Keyboard input, Backspace and Enter were tested in QEMU.

![Keyboard input](screenshots/part2_task1_keyboard.png)

### Task 2 - Input Buffering

A circular buffer stores characters received from the keyboard.
The head and tail variables track where characters are stored
and retrieved.

The getc() function retrieves a character and waits when the
buffer is empty. The readline() function collects characters
until Enter is pressed.

```c
c = input_buffer[tail];
tail = (tail + 1) % INPUT_BUFFER_SIZE;
```

The readline test returned the correct text after using
Backspace to remove unwanted characters.

![Input buffer test](screenshots/part2_task2_readline.png)

### Task 3 - Interactive Terminal

The terminal displays a prompt, reads user input, separates
the command from its arguments and executes the command.

The following commands are implemented:

| Command | Function |
| --- | --- |
| help | Displays available commands |
| echo | Displays supplied text |
| clear | Clears the framebuffer |
| version | Displays the OS version |

Unknown commands display an error message.
Empty input returns to the prompt.

```c
fb_write("tinyos> ");
readline(line, sizeof(line));
```

![Terminal commands](screenshots/part2_task3_commands.png)

### Building and Running Part 2

```bash
make clean && make
make run-curses
```

### Limitations

The keyboard supports basic lowercase characters, numbers
and selected punctuation. The input buffer has a fixed size.
The framebuffer wraps rather than scrolling.

### Acknowledgements for Part 2

I used lecture materials, Google and YouTube to help with
understanding the topics covered in this worksheet. I also
used ChatGPT for coding assistance, explanations and
troubleshooting. The code was compiled and tested on the
UWE CSCT Cloud server using QEMU.
