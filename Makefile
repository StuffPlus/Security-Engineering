CC=gcc
CFLAGS=-m32 -fno-stack-protector -z execstack

all: exploit10_solution find_stack_10

exploit10_solution: exploit10_solution.c
	$(CC) $(CFLAGS) -o exploit10_solution exploit10_solution.c

find_stack_10: find_stack_10.c
	$(CC) $(CFLAGS) -o find_stack_10 find_stack_10.c

clean:
	rm -f exploit10_solution find_stack_10
