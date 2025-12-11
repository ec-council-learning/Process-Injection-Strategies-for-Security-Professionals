.POSIX:

CC=gcc
CFLAGS=-Wall -Wextra

all: victim hello.bin

victim: victim.c
	${CC} ${CFLAGS} -o victim victim.c

hello.o: hello.s
	as -o hello.o hello.s

hello.bin: hello.o
	objcopy -O binary -j .text hello.o hello.bin

clean:
	rm -f hello.o victim hello.bin vdso.elf

.PHONY: all clean
