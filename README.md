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

The bootloader is important because the processor needs a way to locate and execute the kernel. GRUB handles the initial loading process, allowing the kernel to start without implementing a separate bootloader from scratch.

The Multiboot header allows GRUB to recognise the kernel as a compatible executable. It contains a magic number, flags and a checksum.

The infinite loop prevents execution from continuing into unrelated memory after the initial instruction. Checking the value of EAX provides a simple way to confirm that the processor reached the kernel code.

QEMU was used because it provides a virtual machine where the kernel can be tested without restarting or modifying the host computer.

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

The stack provides temporary memory for function arguments, return addresses and local variables. The stack pointer ESP keeps track of the current position within the stack.

The arguments are pushed in reverse order according to the calling convention used by the C functions. After the function returns, adding 12 to ESP removes the three four-byte arguments from the stack.

Combining assembly and C makes kernel development more manageable. Assembly is useful for low-level processor operations, while C provides a simpler way to implement calculations and more complex functionality.

Testing three different arithmetic functions demonstrates that arguments can be passed correctly and that return values can be retrieved from the C functions.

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

The VGA text framebuffer contains 80 columns and 25 rows. Each position occupies two bytes. One byte represents the character and the other contains its colour attributes.

The colour attribute is shifted by eight bits before being combined with the character. This allows both values to be written together into the framebuffer.

The cursor position is represented internally as an index. Converting X and Y coordinates into this index allows text to be displayed at specific screen locations.

The driver also handles newline characters by moving the cursor to the beginning of the next row. Clearing the framebuffer involves replacing its contents with spaces and resetting the cursor.

Unlike a normal C application, the kernel cannot depend on standard output functions such as printf. The framebuffer driver therefore provides the basic output functionality required by the operating system.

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

An interrupt allows the processor to respond to a hardware event without continuously checking whether a key has been pressed.

The Programmable Interrupt Controller is responsible for forwarding hardware interrupt requests to the processor. Remapping the PIC prevents hardware interrupts from conflicting with reserved processor exception numbers.

The Interrupt Descriptor Table stores information about interrupt handlers. Keyboard IRQ1 is mapped to interrupt vector 33 in this implementation.

When a keyboard interrupt occurs, the assembly handler saves the processor registers before calling the C interrupt handler. The registers are restored before returning to the interrupted code.

The keyboard produces scan codes rather than ASCII characters directly. A lookup table converts supported scan codes into characters, while key release events are ignored.

After processing the interrupt, an acknowledgement is sent to the PIC so that further keyboard interrupts can be handled.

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

The circular buffer has 256 positions and uses two indexes called head and tail. The head identifies the next writing position, while the tail identifies the next reading position.

When an index reaches the end of the buffer, the modulo operation allows it to return to the beginning. This means that the same memory can be reused without shifting all the stored characters.

When the buffer is full, additional characters are discarded rather than overwriting unread input.

The getc function temporarily disables interrupts while accessing the shared buffer. When no characters are available, the processor waits for another interrupt instead of continuously checking the buffer.

The readline function checks the destination buffer size before storing characters. One position is reserved for the null terminator, which marks the end of the string.

Backspace decreases the current input length and removes the previous visible character. Enter finishes the input operation and allows the completed string to be processed.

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

The terminal combines the keyboard driver, input buffer and framebuffer into a single interactive interface.

After displaying the prompt, the terminal waits for a complete line of input. The first word is treated as the command, while the remaining text is treated as its arguments.

A string comparison function checks the entered command against the supported command names. The corresponding operation is then performed before displaying another prompt.

The echo command demonstrates argument processing because it displays the text supplied after the command name. The help and version commands provide information, while clear resets the framebuffer.

During testing, characters initially appeared twice because both the interrupt handler and readline displayed keyboard input. This was corrected by making the interrupt handler responsible only for storing characters and allowing readline to handle their display.

This separation also prevents Backspace from deleting the prompt when the current input line is empty.

The terminal demonstrates how the individual drivers developed throughout the worksheet can work together to provide a basic operating system interface.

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
