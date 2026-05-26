CC = gcc
CFLAGS = -m32 -g -fno-stack-protector -z execstack

all: exploit7

exploit7: exploit7.c
	$(CC) $(CFLAGS) -o exploit7 exploit7.c

clean:
	rm -f exploit7 *.o
