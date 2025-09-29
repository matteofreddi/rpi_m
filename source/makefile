CROSS=arm-none-eabi-
CFLAGS=-O2 -Wall -nostdlib -ffreestanding -I.
LDFLAGS=-T linker.ld

all: kernel.img

kernel.img: startup.o kernel.o framebuffer.o
	$(CROSS)ld $(LDFLAGS) -o kernel.elf $^
	$(CROSS)objcopy kernel.elf -O binary kernel.img

%.o: %.c
	$(CROSS)gcc $(CFLAGS) -c $< -o $@

%.o: %.S
	$(CROSS)gcc $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o *.elf *.img
