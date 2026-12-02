.PHONY: all run clean

all: os.iso

loader.o: source/loader.asm
	nasm -f elf source/loader.asm -o loader.o

kmain.o: source/kmain.c
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -c source/kmain.c -o kmain.o

kernel.elf: loader.o kmain.o source/link.ld
	ld -T source/link.ld -melf_i386 loader.o kmain.o -o kernel.elf

os.iso: kernel.elf iso/boot/grub/menu.lst iso/boot/grub/stage2_eltorito
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f *.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt
