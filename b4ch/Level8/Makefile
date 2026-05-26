CC = gcc
CFLAGS = -m32 -g -fno-stack-protector -z execstack

all: exploit8

exploit8: exploit8.c
	$(CC) $(CFLAGS) -o exploit8 exploit8.c

clean:
	rm -f exploit8 *.o
