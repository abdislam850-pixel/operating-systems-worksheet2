.PHONY: all run run-curses clean

OBJECTS = loader.o kmain.o io.o frame_buffer.o pic.o keyboard.o interrupts.o interrupt_asm.o input_buffer.o terminal.o
CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector -Wall -Wextra

all: os.iso

loader.o: source/loader.asm
	nasm -f elf $< -o $@

io.o: source/io.asm
	nasm -f elf $< -o $@

kmain.o: source/kmain.c drivers/frame_buffer.h
	gcc $(CFLAGS) -c $< -o $@

frame_buffer.o: drivers/frame_buffer.c drivers/frame_buffer.h
	gcc $(CFLAGS) -c $< -o $@

kernel.elf: $(OBJECTS) source/link.ld
	ld -T source/link.ld -melf_i386 $(OBJECTS) -o kernel.elf

os.iso: kernel.elf iso/boot/grub/menu.lst iso/boot/grub/stage2_eltorito
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32

run-curses: os.iso
	qemu-system-i386 -display curses -monitor telnet:127.0.0.1:45454,server,nowait -serial none -boot d -cdrom os.iso -m 32 -no-reboot

clean:
	rm -f *.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

pic.o: drivers/pic.c drivers/pic.h
	gcc $(CFLAGS) -c $< -o $@

keyboard.o: drivers/keyboard.c drivers/keyboard.h
	gcc $(CFLAGS) -c $< -o $@

interrupts.o: drivers/interrupts.c drivers/interrupts.h
	gcc $(CFLAGS) -c $< -o $@

interrupt_asm.o: drivers/interrupt_asm.asm
	nasm -f elf $< -o $@

input_buffer.o: drivers/input_buffer.c drivers/input_buffer.h
	gcc $(CFLAGS) -c $< -o $@

terminal.o: drivers/terminal.c drivers/terminal.h drivers/input_buffer.h drivers/frame_buffer.h
	gcc $(CFLAGS) -c $< -o $@
