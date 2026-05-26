CC = gcc
CFLAGS = -m32 -g -fno-stack-protector -z execstack

all: exploit6

exploit6: exploit6.c
	$(CC) $(CFLAGS) -o exploit6 exploit6.c

clean:
	rm -f exploit6 *.o
