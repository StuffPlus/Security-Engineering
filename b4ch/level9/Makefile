CC = gcc
CFLAGS = -m32 -g -fno-stack-protector -z execstack

all: exploit9

exploit9: exploit9.c
	$(CC) $(CFLAGS) -o exploit9 exploit9.c

clean:
	rm -f exploit9 *.o
