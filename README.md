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