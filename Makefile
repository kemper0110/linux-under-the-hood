CC = gcc
CFLAGS = -ffreestanding -fno-stack-protector
LDFLAGS = -nostdlib -static

app: main.c start.c syscall.S Makefile
	$(CC) $(LDFLAGS) $(CFLAGS) main.c start.c syscall.S -o $@

.PHONY: run clean
run: app
	./app

clean:
	$(RM) app
